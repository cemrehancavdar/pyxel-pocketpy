// entry.c — Main entry point: PocketPy + pyxel-cffi WASM
//
// Initializes PocketPy, registers the pyxel module, fetches pyxel_shim.py
// and the user's game.py from the server, and starts the Pyxel game loop.

#include "pocketpy/pocketpy.h"
#include "pyxel_extern.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <emscripten.h>
#include <emscripten/html5.h>

// Defined in pocketpy_bridge.c
extern void register_pyxel_module(void);

// ---------------------------------------------------------------------------
// C callbacks passed to pyxel_run()
// ---------------------------------------------------------------------------

static void c_update(void) {
    const char* name = pyxel_get_update_name();
    if (name[0] == '\0') return;
    char buf[300];
    snprintf(buf, sizeof(buf), "%s()", name);
    if (!py_exec(buf, "<frame>", EXEC_MODE, NULL)) {
        py_printexc();
        py_clearexc(NULL);
    }
}

static void c_draw(void) {
    const char* name = pyxel_get_draw_name();
    if (name[0] == '\0') return;
    char buf[300];
    snprintf(buf, sizeof(buf), "%s()", name);
    if (!py_exec(buf, "<frame>", EXEC_MODE, NULL)) {
        py_printexc();
        py_clearexc(NULL);
    }
}

// ---------------------------------------------------------------------------
// JS helpers: fetch files synchronously
// ---------------------------------------------------------------------------

EM_JS(char*, js_fetch_sync, (const char* url_ptr), {
    var url = UTF8ToString(url_ptr);
    var xhr = new XMLHttpRequest();
    xhr.open('GET', url, false);
    xhr.send();
    if (xhr.status !== 200) {
        return 0;
    }
    var text = xhr.responseText;
    var len = lengthBytesUTF8(text) + 1;
    var buf = _malloc(len);
    stringToUTF8(text, buf, len);
    return buf;
});

EM_JS(const char*, js_get_game_url, (), {
    var url = window.PYXEL_GAME || 'game.py';
    var len = lengthBytesUTF8(url) + 1;
    var buf = _malloc(len);
    stringToUTF8(url, buf, len);
    return buf;
});

// ---------------------------------------------------------------------------
// Helper: fetch and execute a Python file
// ---------------------------------------------------------------------------

static int exec_py_file(const char* url, const char* label) {
    printf("[pyxel-pocketpy] Fetching %s...\n", url);
    char* code = js_fetch_sync(url);
    if (!code) {
        printf("[pyxel-pocketpy] Failed to fetch %s!\n", url);
        return 0;
    }
    int ok = py_exec(code, label, EXEC_MODE, NULL);
    if (!ok) {
        py_printexc();
        py_clearexc(NULL);
        printf("[pyxel-pocketpy] %s execution failed!\n", label);
    }
    free(code);
    return ok;
}

// ---------------------------------------------------------------------------
// Entry point
// ---------------------------------------------------------------------------

int main(void) {
    printf("[pyxel-pocketpy] Initializing PocketPy...\n");

    // 1. Initialize PocketPy
    py_initialize();

    // 2. Register the pyxel module (C functions + constants)
    register_pyxel_module();

    // 3. Fetch and run the compatibility shim
    if (!exec_py_file("pyxel_shim.py", "pyxel_shim.py")) {
        py_finalize();
        return 1;
    }

    // 4. Fetch and run the game
    char* game_url = (char*)js_get_game_url();
    int ok = exec_py_file(game_url, "game.py");
    free(game_url);
    if (!ok) {
        py_finalize();
        return 1;
    }

    // 5. Start the Pyxel game loop
    pyxel_set_callback_names(
        "_pyxel_update_trampoline",
        "_pyxel_draw_trampoline"
    );

    printf("[pyxel-pocketpy] Starting game loop...\n");
    pyxel_run(c_update, c_draw);

    // Never reached on web
    py_finalize();
    return 0;
}
