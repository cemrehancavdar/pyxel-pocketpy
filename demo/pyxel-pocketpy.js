// pyxel-pocketpy.js — PocketPy-based Pyxel web runtime
// Fork of pyxel.js with Pyodide replaced by PocketPy WASM
const PYXEL_WASM_PATH = "game.js";  // Emscripten output (loads game.wasm)
const PYXEL_SHIM_PATH = "pyxel_shim.py";
const PYXEL_LOGO_PATH = "images/pyxel_logo_76x32.png";
const TOUCH_TO_START_PATH = "images/touch_to_start_114x14.png";
const CLICK_TO_START_PATH = "images/click_to_start_114x14.png";
const GAMEPAD_CROSS_PATH = "images/gamepad_cross_98x98.png";
const GAMEPAD_BUTTON_PATH = "images/gamepad_button_98x98.png";
const GAMEPAD_MENU_PATH = "images/gamepad_menu_92x26.png";

window.pyxelContext = {
  resolveInput: null,
  initialized: false,
  canvas: null,
  params: null,
  hasFatalError: false,
};

const _virtualGamepadStates = [
  false, // Up
  false, // Down
  false, // Left
  false, // Right
  false, // A
  false, // B
  false, // X
  false, // Y
  false, // Start
  false, // Back
];

// Safari emits Arrow key events with location=3 (numpad), which Emscripten
// does not recognize. Re-dispatch them with location=0 (standard).
if (/safari/i.test(navigator.userAgent) && !/chrome/i.test(navigator.userAgent)) {
  const fixArrowEvent = (event) => {
    if (event.isTrusted && event.location === 3 && event.key.startsWith("Arrow")) {
      event.stopImmediatePropagation();
      event.preventDefault();
      document.dispatchEvent(
        new KeyboardEvent(event.type, {
          key: event.key,
          code: event.code,
          location: 0,
          keyCode: event.keyCode,
          repeat: event.repeat,
          ctrlKey: event.ctrlKey,
          shiftKey: event.shiftKey,
          altKey: event.altKey,
          metaKey: event.metaKey,
          bubbles: true,
          cancelable: true,
        }),
      );
    }
  };
  document.addEventListener("keydown", fixArrowEvent, true);
  document.addEventListener("keyup", fixArrowEvent, true);
}

// Keyboard key correction for non-US layouts (e.g. JIS, AZERTY)
// Emscripten's SDL2 maps physical keys through a US-layout table, producing
// incorrect keycodes for non-US keyboards. This builds a persistent per-key
// correction map from SDL scancode to the actual character, using the browser's
// KeyboardEvent.key (which reflects the true layout).
//
// Unlike the previous queue-based approach, this map is keyed by physical key
// (SDL scancode) so it never goes out of sync between keydown and keyup events.
// The same correction is used for both press and release of a given key.
const _scanCorrection = {}; // Maps SDL scancode to unshifted char code

// SDL scancodes for printable ASCII keys (USB HID usage codes)
const _CODE_TO_SCANCODE = {
  KeyA: 4, KeyB: 5, KeyC: 6, KeyD: 7, KeyE: 8, KeyF: 9,
  KeyG: 10, KeyH: 11, KeyI: 12, KeyJ: 13, KeyK: 14, KeyL: 15,
  KeyM: 16, KeyN: 17, KeyO: 18, KeyP: 19, KeyQ: 20, KeyR: 21,
  KeyS: 22, KeyT: 23, KeyU: 24, KeyV: 25, KeyW: 26, KeyX: 27,
  KeyY: 28, KeyZ: 29,
  Digit1: 30, Digit2: 31, Digit3: 32, Digit4: 33, Digit5: 34,
  Digit6: 35, Digit7: 36, Digit8: 37, Digit9: 38, Digit0: 39,
  Space: 44, Minus: 45, Equal: 46, BracketLeft: 47, BracketRight: 48,
  Backslash: 49, Semicolon: 51, Quote: 52, Backquote: 53,
  Comma: 54, Period: 55, Slash: 56,
};
document.addEventListener(
  "keydown",
  (event) => {
    if (
      event.key.length === 1 &&
      !event.shiftKey && !event.ctrlKey && !event.altKey && !event.metaKey
    ) {
      const scancode = _CODE_TO_SCANCODE[event.code];
      if (scancode !== undefined) {
        _scanCorrection[scancode] = event.key.charCodeAt(0);
      }
    }
  },
  true,
);

// ---------------------------------------------------------------------------
// Public API
// ---------------------------------------------------------------------------

const launchPyxel = async (params) => {
  console.log("Launch Pyxel with PocketPy");
  console.log(params);

  _suppressTouchZoomGestures();
  _allowGamepadConnection();

  const canvas = await _createScreenElements();
  await _waitForInput();

  window.pyxelContext.initialized = true;
  window.pyxelContext.canvas = canvas;
  window.pyxelContext.params = params;
  window.pyxelContext.hasFatalError = false;

  // Set game file for entry.c to fetch
  window.PYXEL_GAME = params.name || "game.py";

  // Set up Emscripten Module
  window.ENV = { SDL_EMSCRIPTEN_KEYBOARD_ELEMENT: "#canvas" };
  window.Module = {
    canvas: canvas,
    onRuntimeInitialized: () => { canvas.focus(); },
    print: (t) => { console.log("[pkpy]", t); },
    printErr: (t) => {
      console.error("[pkpy]", t);
      if (t.includes("Traceback") || t.includes("Error")) {
        _displayErrorOverlay(t);
      }
    },
  };

  // Load the PocketPy + Pyxel WASM
  try {
    const scriptDir = _scriptDir;
    await _loadScript(scriptDir + PYXEL_WASM_PATH);
  } catch (error) {
    _displayFatalErrorOverlay(error);
  }
};

const resetPyxel = async () => {
  location.reload();
};

const dropFileToPyxel = (name, data) => {
  // File drop not supported in PocketPy runtime
};

// ---------------------------------------------------------------------------
// Initialization
// ---------------------------------------------------------------------------

const _initialize = () => {
  _setIcon();
  _setStyleSheet();
  _registerCustomElements();
  _hookGlobalErrors();
};

const _scriptDir = (() => {
  // Try local script dir first, fall back to Pyxel CDN for images
  for (const script of document.getElementsByTagName("script")) {
    const match = script.src.match(/(^|.*\/)pyxel-pocketpy\.js$/);
    if (match) return match[1];
  }
  return "";
})();

// Image assets are loaded from the Pyxel CDN
const _imageDir = "https://cdn.jsdelivr.net/gh/kitao/pyxel/wasm/";

const _setIcon = () => {
  const iconLink = document.createElement("link");
  iconLink.rel = "icon";
  iconLink.href = `${_imageDir}images/pyxel_icon_64x64.ico`;
  document.head.appendChild(iconLink);
};

const _setStyleSheet = () => {
  const styleSheetLink = document.createElement("link");
  styleSheetLink.rel = "stylesheet";
  styleSheetLink.href = `${_imageDir}pyxel.css`;
  document.head.appendChild(styleSheetLink);
};

const _registerCustomElements = () => {
  window.customElements.define("pyxel-run", PyxelRunElement);
  window.customElements.define("pyxel-play", PyxelPlayElement);
  window.customElements.define("pyxel-edit", PyxelEditElement);
};

const _hookGlobalErrors = () => {
  window.addEventListener("error", (event) => {
    _displayFatalErrorOverlay(event.error || event.message || event);
  });

  window.addEventListener("unhandledrejection", (event) => {
    _displayFatalErrorOverlay(event.reason || event);
  });
};

const _allowGamepadConnection = () => {
  window.addEventListener("gamepadconnected", (event) => {
    console.log(`Connected '${event.gamepad.id}'`);
  });
};

const _suppressTouchZoomGestures = () => {
  // Ensure viewport disables pinch/double-tap zoom
  let meta = document.querySelector('meta[name="viewport"]');
  if (!meta) {
    meta = document.createElement("meta");
    meta.name = "viewport";
    document.head.appendChild(meta);
  }
  meta.content =
    "width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no";

  // Suppress pinch-to-zoom by preventing multi-touch gestures
  const pinchHandler = (event) => {
    if (event.touches && event.touches.length > 1) {
      event.preventDefault();
    }
  };
  document.addEventListener("touchstart", pinchHandler, { passive: false });
  document.addEventListener("touchmove", pinchHandler, { passive: false });
};

// ---------------------------------------------------------------------------
// Screen elements
// ---------------------------------------------------------------------------

const _setMinWidthFromRatio = (selector, screenSize) => {
  const elem = document.querySelector(selector);
  if (!elem) {
    return;
  }

  const minWidthRatio = parseFloat(
    getComputedStyle(elem).getPropertyValue("--min-width-ratio"),
  );
  elem.style.minWidth = `${screenSize * minWidthRatio}px`;
};

const _updateScreenElementsSize = () => {
  const pyxelScreen = document.querySelector("div#pyxel-screen");
  const { width, height } = pyxelScreen.getBoundingClientRect();
  const screenSize = Math.max(width, height);

  _setMinWidthFromRatio("img#pyxel-logo", screenSize);
  _setMinWidthFromRatio("img#pyxel-prompt", screenSize);
  _setMinWidthFromRatio("img#pyxel-gamepad-cross", screenSize);
  _setMinWidthFromRatio("img#pyxel-gamepad-button", screenSize);
  _setMinWidthFromRatio("img#pyxel-gamepad-menu", screenSize);
};

const _waitForEvent = (target, ...events) =>
  new Promise((resolve) => {
    const listener = (...args) => {
      for (const ev of events) {
        target.removeEventListener(ev, listener);
      }
      resolve(...args);
    };
    for (const ev of events) {
      target.addEventListener(ev, listener);
    }
  });

const _createScreenElements = async () => {
  let pyxelScreen = document.querySelector("div#pyxel-screen");
  if (!pyxelScreen) {
    pyxelScreen = document.createElement("div");
    pyxelScreen.id = "pyxel-screen";
    if (!document.body) {
      document.body = document.createElement("body");
    }
    document.body.appendChild(pyxelScreen);
  }

  pyxelScreen.oncontextmenu = (event) => event.preventDefault();
  let resizeTimer;
  window.addEventListener("resize", () => {
    clearTimeout(resizeTimer);
    resizeTimer = setTimeout(_updateScreenElementsSize, 100);
  });

  // Handle file drop
  pyxelScreen.addEventListener("dragover", (e) => {
    e.preventDefault();
    e.dataTransfer.dropEffect = "copy";
  });
  pyxelScreen.addEventListener("drop", (e) => {
    e.preventDefault();
    const file = e.dataTransfer.files?.[0];
    if (file) {
      file.arrayBuffer().then((buf) => dropFileToPyxel(file.name, buf));
    }
  });

  // Add canvas for SDL2
  const sdl2Canvas = document.createElement("canvas");
  sdl2Canvas.id = "canvas";
  sdl2Canvas.tabIndex = -1;
  pyxelScreen.appendChild(sdl2Canvas);

  // Add image for logo
  const logoImage = document.createElement("img");
  logoImage.id = "pyxel-logo";
  logoImage.src = `${_imageDir}${PYXEL_LOGO_PATH}`;
  logoImage.tabIndex = -1;
  await _waitForEvent(logoImage, "load");
  await new Promise((resolve) => setTimeout(resolve, 50));
  pyxelScreen.appendChild(logoImage);
  _updateScreenElementsSize();

  return sdl2Canvas;
};

// ---------------------------------------------------------------------------
// Script loading
// ---------------------------------------------------------------------------

const _loadScript = async (scriptSrc) => {
  const script = document.createElement("script");
  script.src = scriptSrc;
  const firstScript = document.getElementsByTagName("script")[0];
  firstScript.parentNode.insertBefore(script, firstScript);
  await _waitForEvent(script, "load");
};

// ---------------------------------------------------------------------------
// Error handling
// ---------------------------------------------------------------------------

const _displayErrorOverlay = (message) => {
  console.error(message);
  const pyxelScreen = document.getElementById("pyxel-screen");
  let overlay = document.getElementById("pyxel-error-overlay");
  if (!overlay) {
    overlay = document.createElement("pre");
    overlay.id = "pyxel-error-overlay";
    Object.assign(overlay.style, {
      position: "absolute",
      top: "10px",
      left: "12px",
      right: "12px",
      bottom: "10px",
      zIndex: 1000,
      margin: "0",
      padding: "8px",
      boxSizing: "border-box",
      overflow: "auto",
      background: "rgba(0,0,0,0.7)",
      color: "#fff",
      fontSize: "12px",
    });
    pyxelScreen.appendChild(overlay);
  }
  overlay.textContent = message;
  overlay.scrollTop = overlay.scrollHeight;
};

const _formatUnknownError = (error) => {
  if (!error) {
    return "Unknown error";
  }
  if (typeof error === "string") {
    return error;
  }
  const name = error.name || "Error";
  const message = error.message || String(error);
  const stack = error.stack || "";
  return `${name}: ${message}${stack ? `\n${stack}` : ""}`;
};

const _displayFatalErrorOverlay = (error) => {
  window.pyxelContext.hasFatalError = true;
  _displayErrorOverlay(_formatUnknownError(error));
};

// File operations handled by Emscripten FS

// ---------------------------------------------------------------------------
// Input and startup
// ---------------------------------------------------------------------------

const _isTouchDevice = () =>
  window.matchMedia("(pointer: coarse)").matches;

const _waitForInput = async () => {
  const pyxelScreen = document.querySelector("div#pyxel-screen");
  const logoImage = document.querySelector("img#pyxel-logo");
  logoImage.remove();

  const promptImage = document.createElement("img");
  promptImage.id = "pyxel-prompt";
  promptImage.src = `${_imageDir}${_isTouchDevice() ? TOUCH_TO_START_PATH : CLICK_TO_START_PATH}`;
  await _waitForEvent(promptImage, "load");
  pyxelScreen.appendChild(promptImage);
  _updateScreenElementsSize();

  await new Promise((resolve) => {
    window.pyxelContext.resolveInput = () => {
      window.pyxelContext.resolveInput = null;
      resolve();
    };
    _waitForEvent(document.body, "click", "touchstart").then(() => {
      if (window.pyxelContext.resolveInput) {
        window.pyxelContext.resolveInput();
      }
    });
  });

  promptImage.remove();
  await new Promise((resolve) => setTimeout(resolve, 1));
};



// ---------------------------------------------------------------------------
// Virtual gamepad
// ---------------------------------------------------------------------------

const _updateGamepadStateFromTouch = (clientX, clientY, crossRect, buttonRect, menuRect) => {
  const size = crossRect.width;
  const crossX = (clientX - crossRect.left) / size - 0.5;
  const crossY = (clientY - crossRect.bottom) / size + 0.5;
  const buttonX = (clientX - buttonRect.right) / size + 0.5;
  const buttonY = (clientY - buttonRect.bottom) / size + 0.5;
  const menuX = (clientX - menuRect.left) / size;
  const menuY = (clientY - menuRect.bottom) / size + 0.5;

  if (crossX ** 2 + crossY ** 2 <= 0.5 ** 2) {
    const angle = (Math.atan2(-crossY, crossX) * 180) / Math.PI;
    if (angle > 22.5 && angle < 157.5) {
      _virtualGamepadStates[0] = true; // Up
    }
    if (angle > -157.5 && angle < -22.5) {
      _virtualGamepadStates[1] = true; // Down
    }
    if (Math.abs(angle) >= 112.5) {
      _virtualGamepadStates[2] = true; // Left
    }
    if (Math.abs(angle) <= 67.5) {
      _virtualGamepadStates[3] = true; // Right
    }
  }

  if (buttonX ** 2 + buttonY ** 2 <= 0.5 ** 2) {
    const angle = (Math.atan2(-buttonY, buttonX) * 180) / Math.PI;
    if (angle > -135 && angle < -45) {
      _virtualGamepadStates[4] = true; // A
    }
    if (Math.abs(angle) <= 45) {
      _virtualGamepadStates[5] = true; // B
    }
    if (Math.abs(angle) >= 135) {
      _virtualGamepadStates[6] = true; // X
    }
    if (angle > 45 && angle < 135) {
      _virtualGamepadStates[7] = true; // Y
    }
  }

  if (menuX >= 0.0 && menuX <= 1.0 && menuY >= 0.2 && menuY <= 0.5) {
    if (menuX >= 0.5) {
      _virtualGamepadStates[8] = true; // Start
    } else {
      _virtualGamepadStates[9] = true; // Back
    }
  }
};

const _addVirtualGamepad = (mode) => {
  if (mode !== "enabled" || !_isTouchDevice()) {
    return;
  }

  if (
    document.getElementById("pyxel-gamepad-cross") ||
    document.getElementById("pyxel-gamepad-button") ||
    document.getElementById("pyxel-gamepad-menu")
  ) {
    return;
  }

  // Make canvas smaller
  document.querySelector("canvas#canvas").style.height = "80%";

  const pyxelScreen = document.querySelector("div#pyxel-screen");

  const createGamepadElement = (id, path) => {
    const img = document.createElement("img");
    img.id = id;
    img.src = `${_imageDir}${path}`;
    img.tabIndex = -1;
    img.onload = () => {
      pyxelScreen.appendChild(img);
      _updateScreenElementsSize();
    };
    return img;
  };

  const gamepadCrossImage = createGamepadElement("pyxel-gamepad-cross", GAMEPAD_CROSS_PATH);
  const gamepadButtonImage = createGamepadElement("pyxel-gamepad-button", GAMEPAD_BUTTON_PATH);
  const gamepadMenuImage = createGamepadElement("pyxel-gamepad-menu", GAMEPAD_MENU_PATH);

  // Set touch event handler
  const touchHandler = (event) => {
    const crossRect = gamepadCrossImage.getBoundingClientRect();
    const buttonRect = gamepadButtonImage.getBoundingClientRect();
    const menuRect = gamepadMenuImage.getBoundingClientRect();
    _virtualGamepadStates.fill(false);
    for (const touch of event.touches) {
      const { clientX, clientY } = touch;
      _updateGamepadStateFromTouch(clientX, clientY, crossRect, buttonRect, menuRect);
    }
    event.preventDefault();
  };

  document.addEventListener("touchstart", touchHandler, { passive: false });
  document.addEventListener("touchmove", touchHandler, { passive: false });
  document.addEventListener("touchend", touchHandler, { passive: false });
};

// Command execution handled by entry.c (fetches shim + game.py)

// ---------------------------------------------------------------------------
// Custom elements
// ---------------------------------------------------------------------------

class PyxelBaseElement extends HTMLElement {
  attributeChangedCallback(name, _oldValue, newValue) {
    this[name] = newValue;
  }
}

class PyxelRunElement extends PyxelBaseElement {
  static get observedAttributes() {
    return ["root", "name", "script", "packages", "gamepad"];
  }

  connectedCallback() {
    launchPyxel({
      command: "run",
      root: this.root,
      name: this.name,
      script: this.script,
      packages: this.packages,
      gamepad: this.gamepad,
    });
  }
}

class PyxelPlayElement extends PyxelBaseElement {
  static get observedAttributes() {
    return ["root", "name", "packages", "gamepad"];
  }

  connectedCallback() {
    launchPyxel({
      command: "play",
      root: this.root,
      name: this.name,
      packages: this.packages,
      gamepad: this.gamepad,
    });
  }
}

class PyxelEditElement extends PyxelBaseElement {
  static get observedAttributes() {
    return ["root", "name", "editor"];
  }

  connectedCallback() {
    launchPyxel({
      command: "edit",
      root: this.root,
      name: this.name,
      editor: this.editor,
    });
  }
}

_initialize();
