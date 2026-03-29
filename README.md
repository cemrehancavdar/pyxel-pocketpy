# pyxel-pocketpy

I got curious about [pyxel#647](https://github.com/kitao/pyxel/issues/647) and spent some time seeing if [PocketPy](https://github.com/pocketpy/pocketpy) could replace Pyodide for [Pyxel](https://github.com/kitao/pyxel) web export. Short answer: kind of. This repo is what came out of that.

Not a suggestion to change Pyxel. Just an experiment I did with Claude.

**Update:** Kitao (Pyxel's author) already has an official PocketPy branch with all examples working: [kitao/pyxel@pocketpy](https://github.com/kitao/pyxel/tree/pocketpy). Go look at that instead.

**[Try the live demo](https://cemrehancavdar.github.io/pyxel-pocketpy/)** (Pyxel's 06_click_game running on PocketPy, 1.1 MB WASM)

## Size

Pyodide currently downloads about 9.8 MB. Swapping in PocketPy:

| Build | WASM |
|---|---|
| Pyodide (current) | 9.8 MB |
| PocketPy, all features | 4.9 MB |
| PocketPy, draw/input/audio only | 1.1 MB |

Honestly most of the savings come from making pyxel-core's heavy deps optional with Cargo feature flags (symphonia, image, gif, noise, zip, serde, toml). That has nothing to do with PocketPy and would help the Pyodide build too.

## What works

5 official Pyxel examples run without changes:

- 01_hello_pyxel (loads a PNG)
- 02_jump_game (loads .pyxres)
- 04_sound_api (Sound.set, MML music, play/stop)
- 06_click_game (mouse input, math)
- 08_triangle_api (tri/trib drawing)

3 more work after small edits to avoid PocketPy syntax gaps.

## PocketPy gaps

These Python patterns don't work in PocketPy:

| Pattern | Workaround |
|---|---|
| `"a" "b"` (implicit concat) | `"a" + "b"` |
| `for a, (b, c) in ...` (nested unpack) | index access |
| `lst[:] = [...]` (slice assign) | clear + extend |
| `a if x else b if y else c` (nested ternary) | if/elif/else |
| `[x for a in b for c in d]` (nested list comp) | nested loops |
| `f"{x:06X}"` (some format specs) | hex() + zfill() |

## How it fits together

```
pyxel-core (untouched, not one line changed)
    |
pyxel-extern (extern "C" wrappers over pyxel-core's Rust API)
    |
pocketpy_bridge.c (uses PocketPy's C-API to register pyxel as a Python module)
    |
entry.c (WASM entry point, initializes PocketPy, fetches and runs .py files)
    |
pyxel_shim.py (Python layer that adds kwargs, classes, and stdlib shims)
    |
game.py (loaded at runtime, no recompilation to swap games)
```

`pocketpy_bridge.c` and `entry.c` are the glue between PocketPy and pyxel-core. They use PocketPy's C-API (`py_bindfunc`, `py_exec`, `py_initialize`, etc.) to register every pyxel function as a native Python callable. PocketPy's native functions don't support keyword arguments, so `pyxel_shim.py` wraps them with Python functions that do.

The web side uses `pyxel-pocketpy.js`, which is `pyxel.js` with about 40 lines swapped out (Pyodide loading replaced with our WASM). Same `<pyxel-run>` element, same click-to-start, same CSS:

```html
<script src="pyxel-pocketpy.js"></script>
<pyxel-run root="." name="game.py"></pyxel-run>
```

## Files

| File | Lines |
|---|---|
| `src/lib.rs` | 184 |
| `src/pyxel_extern.h` | 147 |
| `src/pocketpy_bridge.c` | 305 |
| `src/entry.c` | 131 |
| `src/Cargo.toml` | 30 |
| `dist/pyxel_shim.py` | 400 |
| `dist/pyxel-pocketpy.js` | 592 (41 new) |
| `dist/index.html` | 8 |

About 1,200 lines of new code.

The `docs/` directory has a pre-built WASM bundle with 06_click_game, served via GitHub Pages.

## Building

You need Rust nightly, Emscripten, and the wasm32-unknown-emscripten target.

```bash
git clone --recursive <repo>

cd pocketpy && python3 prebuild.py && cd ..

cd pyxel/crates
cargo build -p pyxel-extern --release --target wasm32-unknown-emscripten \
    -Zbuild-std=std,panic_abort --features sdl2_dynamic --no-default-features

emcc -c pyxel-extern/pocketpy_bridge.c -Ipocketpy/include/ -Ipyxel-extern/ -Os -DPK_IS_PUBLIC_INCLUDE -o bridge.o
emcc -c pyxel-extern/entry.c -Ipocketpy/include/ -Ipyxel-extern/ -Os -DPK_IS_PUBLIC_INCLUDE -o entry.o
find pocketpy/src/ -name "*.c" -print0 | xargs -0 emcc -Ipocketpy/include/ -Os -c

find . -name "*.o" -print0 | xargs -0 emcc target/.../libpyxel_extern.a \
    -sUSE_SDL=2 -sALLOW_MEMORY_GROWTH=1 -sMIN_WEBGL_VERSION=1 -sMAX_WEBGL_VERSION=2 \
    -sFULL_ES2=1 -sFULL_ES3=1 -sGL_ENABLE_GET_PROC_ADDRESS=1 -Os -o dist/game.js

python3 -m http.server 8767 --directory dist
```

## Updating

Bump the pyxel submodule, run `cargo check`. If a method got renamed, fix the one-liner in `lib.rs`. Rebuild. That's the whole maintenance story.

## License

MIT. Pyxel is MIT. PocketPy is MIT.
