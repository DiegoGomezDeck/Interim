# AltoAlan for the browser (Emscripten)

The AltoAlan core (`cpp/AltoAlan`) and its file Adapters (`cpp/AltoAlanPlatform`) compiled to WebAssembly with a host
that draws the Alto screen on a plain HTML `<canvas>` and feeds the browser's keyboard and mouse to the core's
`InputDevices`. No SDL, no WebGL.
This folder is outside `cpp/`, so Babel never converts it.

## Layout (after g3m's `Emscripten/`)

- `AltoAlanEmscripten/AltoAlanEmscripten/`: the host. Files named `*_Emscripten.cpp` use Emscripten's APIs; the rest is
  plain C++, tested natively.
  - `AltoScreen` (interface) and `FrameBufferScreen` (its Adapter over the core's `FrameBuffer`): all the host
    knows of the display. `ScreenRGBA`: an `AltoScreen` as canvas RGBA bytes.
  - `KeyboardEventCodes`, `MouseEventButtons`: browser codes to `AltoKey`, `KeysetKey` and `MouseButton`.
  - `AltoIIRunner`: one browser frame of the `AltoII`, 98039 cycles; halts at what is not emulated yet.
  - `SpeedMeter`, `Speed`, `SpeedText`: once a second, the cycles per second, the ratio to a real Alto (one cycle every
    170 ns) and the time a frame took to run and draw, shown under the canvas as
    `5.9 Mcycles/s · 1.00× real time · 11.0 ms/frame`. The browser caps the run at real time (one frame per refresh), so
    the frame time against the refresh (16.7 ms at 60 Hz) tells how much faster the emulator could run.
  - `MonospaceConsoleText`: a text as one `console.log` format, `%c` and its `%` signs doubled, with the monospace style
    that keeps its columns.
  - `Display_Emscripten`, `InputDevices_Emscripten`, `AltoAlan_Emscripten` (the Facade the page starts).
- `AltoAlanAppEmscripten/`: `main.cpp` (embind `startAlto`; logs the `AltoBanner` as one monospace message and shows it
  in `<pre id="altoBanner">` next to the canvas) and `html/index.html`.
- `test/unit/`: doctest suite of the plain C++ host. `test/browser/`: test programs. `test/run-tests.js` runs both in
  headless Chrome, the doctest suite with the PROMs and xmsmall.dsk fetched into its MEMFS, so it boots xmsmall.dsk
  too when the checkout has them.

## Build, test, run

From the repository root, with `CONTAINER_RUNTIME=docker` (emscripten/emsdk:6.0.12 and Playwright 1.56.1 images) or
with a local emsdk (`em++` on the PATH; `node` with playwright-core on `NODE_PATH`, `CHROMIUM_EXECUTABLE` for a local
Chromium):

```
./build-wasm.sh MODE=release        # build/AltoAlanEmscripten/release/app/
./test-wasm.sh                      # unit and browser tests in headless Chrome (release; or debug)
./serve-wasm.sh                     # http://127.0.0.1:8000/?resources=restricted/contralto2&disk=xmsmall.dsk
make -C Emscripten unit-test PLATFORM=native MODE=release      # the host's unit tests with clang++
```

A click on the canvas locks the pointer to it (Escape unlocks it): the Alto takes the mouse's relative motion, so only
with the pointer locked does the Alto cursor follow it to every edge of the screen.

The page and the test programs link with `-sDYNAMIC_EXECUTION=0`: embind and emval build their invokers as closures,
not with `new Function`, so the page compiles no JavaScript at run time and all of it is in its files, where Safari
shows each error with its file and line; `run-tests.js` checks it in Chrome and in WebKit.

`run-tests.js` also runs every script the page compiled (inline scripts and handlers, the glue, any function built
with `new Function`) through JavaScriptCore's `checkSyntax`, Safari's engine, when `jsc` is on the PATH
(`JSC_EXECUTABLE` names another; on Linux `apt-get install libjavascriptcoregtk-bin`); without it the check is skipped.

It also opens the page in WebKit itself, WebKitGTK's MiniBrowser driven by `WebKitWebDriver`, boots xmsmall.dsk there
and fails on any error the page throws, when they are installed (on Linux `apt-get install webkit2gtk-driver xvfb`;
`WEBKIT_WEBDRIVER` and `WEBKIT_MINIBROWSER` name others; with no `DISPLAY` it starts `Xvfb`); otherwise it is skipped.

The ROMs and disks are never built in: the page takes them from file inputs, or `serve-wasm.sh` links the
checkout's `resources/restricted` into the served build folder.
