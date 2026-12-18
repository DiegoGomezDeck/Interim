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
  - `PasteShortcut`: whether a keydown is the paste shortcut, Cmd+V on an Apple platform (`navigator.platform`),
    Ctrl+V elsewhere, by the V the key types in the user's layout.
  - `AltoIIRunner`: runs the `AltoII` the cycles of a browser frame; halts at what is not emulated yet.
  - `RealTimePacer`: the cycles of a browser frame, those a real Alto runs (one every 170 ns) in the time since the
    previous frame, so the Alto runs at real time whatever the display's refresh rate (60, 120, 144 Hz...). It carries
    the fraction of a cycle to the next frame, so it never drifts. The first frame starts the clock and runs no cycles.
    A frame runs at most 50 ms of cycles (three 60 Hz frames): after a hidden tab (no frames for seconds) or a slow
    frame, the Alto falls behind instead of running a burst to catch up, and owes nothing for the time beyond.
  - `SpeedMeter`, `Speed`, `SpeedText`: once a second, the cycles per second, the ratio to a real Alto (one cycle every
    170 ns) and the time a frame took to run and draw, shown under the canvas as
    `5.9 Mcycles/s · 1.00× real time · 8.6 ms/frame`. The `RealTimePacer` caps the run at real time, so the frame time
    against the refresh (16.7 ms at 60 Hz) tells how much faster the emulator could run. The line turns light red
    (`#f66`) when the emulator runs below real time: when the ratio it shows, to two decimals, is below 1.00×
    (`Speed::isBelowRealTime`). The second runs from frame start to frame start, the clock `RealTimePacer` paces by,
    so a frame taking longer than another never reads below real time.
  - `MonospaceConsoleText`: a text as one `console.log` format, `%c` and its `%` signs doubled, with the monospace style
    that keeps its columns.
  - `AudioSampleQueue`, `ResamplingAudioSink`: the Alto's sound (see "Sound" below).
  - `AltoIIActivity`, `DiabloLights`, `ActivityJSON`: the hardware activity panel (see "Hardware activity" below).
  - `DiskPackImage`: a `DiskPack` as the `.dsk` image `DiskPackFile` reads, with what the Alto wrote into it (see
    "Download pack" below).
  - `Display_Emscripten`, `InputDevices_Emscripten`, `AudioOutput_Emscripten`, `AltoAlan_Emscripten` (the Facade the
    page starts).
- `AltoAlanAppEmscripten/`: `main.cpp` (embind `startAlto`, `packImage`; logs the `AltoBanner` as one monospace message and shows it
  in `<pre id="altoBanner">` next to the canvas) and `html/index.html`.
- `test/unit/`: doctest suite of the plain C++ host. `test/browser/`: test programs (display, input, audio, alto: a deleted `AltoAlan_Emscripten` requests no more frames). `test/run-tests.js` runs both in
  headless Chrome, the doctest suite with the PROMs and xmsmall.dsk fetched into its MEMFS, so it boots xmsmall.dsk
  too when the checkout has them. With them it also boots xmsmall.dsk in the page on 30, 60, 144 and 240 Hz displays
  (`requestAnimationFrame` at the next refresh of an emulated display; 60 Hz is headless Chrome's own) and checks that
  it runs at real time, 0.85..1.05× a real Alto's cycles per second (a debug build, too slow for real time, only no
  faster than 1.05×). It checks that the speed line is light red, `rgb(255, 102, 102)`, only when the ratio it shows is
  below 1.00×, and that it is light red on a 10 Hz display, where a frame runs at most 50 ms of cycles, so the Alto runs
  at half speed. It checks the page's URL and drives (see "The page and its URL"), the pack lists served by a route: with
  the resources, `disk0`/`disk`, `disk1`, `none`, a missing pack, a reset per drive change, a pack from the computer
  through the file chooser; with or without them, a missing `resources`, the dropdowns, the URL written with
  `replaceState`, the dropdowns disabled until the runtime is ready, Download pack (see "Download pack").
  `run-tests.js` serves the checkout's `restricted/` under the page, as `serve-wasm.sh` does.

## Build, test, run

From the repository root, with `CONTAINER_RUNTIME=docker` (emscripten/emsdk:6.0.12 and Playwright 1.56.1 images) or
with a local emsdk (`em++` on the PATH; `node` with playwright-core on `NODE_PATH`, `CHROMIUM_EXECUTABLE` for a local
Chromium):

```
./build-wasm.sh MODE=release        # build/AltoAlanEmscripten/release/app/
./test-wasm.sh                      # unit and browser tests in headless Chrome (release; or debug)
./serve-wasm.sh                     # http://127.0.0.1:8000/ boots xmsmall.dsk
make -C Emscripten unit-test PLATFORM=native MODE=release      # the host's unit tests with clang++
```

A click on the canvas locks the pointer to it (Escape unlocks it): the Alto takes the mouse's relative motion, so only
with the pointer locked does the Alto cursor follow it to every edge of the screen.

`InputDevices_Emscripten` hands every key, mouse button and keyset key event to the core's `InputPacer`, which
`AltoAlan_Emscripten` elapses by each frame's cycles. The Alto has no input latches: software reads UTILIN (177030B)
and KBDAD (177034B-177037B) when it likes, and the Alto OS keyboard handler takes one key transition per 60 Hz field.
So the `InputPacer` applies one change at a time, each held two fields (196078 cycles) before the next; a change after
a longer pause applies at once. A press and release that both come between two frames (a quick click, a synthetic
keydown and keyup in one JavaScript task) reach the Alto. `run-tests.js` types a `?` in the Executive that way.

Cmd+V on a Mac, Ctrl+V elsewhere, types the clipboard's text into the Alto while the canvas has the focus (a click on
it gives it). The shortcut's keydown is left to the browser, neither pressed on the Alto nor prevented, so the browser
fires its `paste` event on the canvas; `InputDevices_Emscripten` takes the event's `text/plain` (no permission asked)
and hands it to the core's `PastedText`, which types it through the `InputPacer` as each frame elapses: each
character's key down and up, with SHIFT_RIGHT down around it when the character is shifted, one change each two
fields, about 15 characters a second, half that for shifted ones. `KeyboardCharacters` gives each character its key
from the Alto OS's own table; a carriage return, a line feed or both type RETURN, a tab TAB, and characters the Alto
keyboard cannot type (other control characters, anything outside ASCII) are skipped. While the user holds a key down
the paste waits, so the CTRL of Ctrl+V or a held shift does not change the characters; a key the user presses goes in
between two pasted characters. A new paste goes after the one typing. On a Mac, Ctrl+V stays the Alto's control-V.
`run-tests.js` types a line key by key at the Executive, pastes the same line with `ControlOrMeta+V` and checks the
screen shows both alike.

The page and the test programs link with `-sDYNAMIC_EXECUTION=0`: embind and emval build their invokers as closures,
not with `new Function`, so the page compiles no JavaScript at run time and all of it is in its files, where Safari
shows each error with its file and line; `run-tests.js` checks it in Chrome and in WebKit.

`run-tests.js` also runs every script the page compiled (inline scripts and handlers, the glue, any function built
with `new Function`) through JavaScriptCore's `checkSyntax`, Safari's engine, when `jsc` is on the PATH
(`JSC_EXECUTABLE` names another; on Linux `apt-get install libjavascriptcoregtk-bin`); without it the check is skipped.

It also opens the page in WebKit itself, WebKitGTK's MiniBrowser driven by `WebKitWebDriver`, boots xmsmall.dsk there
and fails on any error the page throws, when they are installed (on Linux `apt-get install webkit2gtk-driver xvfb`;
`WEBKIT_WEBDRIVER` and `WEBKIT_MINIBROWSER` name others; with no `DISPLAY` it starts `Xvfb`); otherwise it is skipped.

The ROMs and disks are never built in: `serve-wasm.sh` links the checkout's `resources/restricted` into the served
build folder, and writes in each `restricted/*/Disks/` an `index.json` with the names of its `.dsk` packs.

## The page and its URL

The URL says what the Alto runs; the page reads it once and boots by itself, with no Start button:

| Parameter | Default | Meaning |
|---|---|---|
| `resources` | `restricted/contralto2` | Folder of the PROMs (`ROM/AltoII/U55`... `C3` and the dispatch PROM `ROM/ACSOURCE.NEW`, always fetched from it) and of the packs (`Disks/`) |
| `disk0` (alias `disk`) | `xmsmall.dsk` | Pack in drive 0, DP0, from `<resources>/Disks/`; `none` for no pack (the screen stays blank) |
| `disk1` | none | Pack in drive 1, DP1, the second Diablo |

`http://127.0.0.1:8000/?disk0=games.dsk&disk1=xmsmall.dsk` boots games.dsk with xmsmall.dsk in drive 1.

Each drive has a dropdown: the packs of `<resources>/Disks/index.json` (with none, only the pack of the URL), None and
From my computer…, which opens a file chooser for a `.dsk`. Choosing a pack resets the Alto: the page deletes the
running `AltoAlan_Emscripten` (its main loop, `AudioContext` and listeners stop) and starts a new one with the PROMs
and both drives' packs, as they were fetched, so what the Alto wrote on them is lost. Choosing a server pack writes it
in the URL with `history.replaceState`, so the link boots the same packs; a pack from the computer cannot go in the
URL, and the status says so. The dropdowns cannot be changed until the runtime is ready. When the PROMs or a pack
cannot be fetched, the status says which and from where.

### Download pack

Each drive has a Download pack button, enabled while an Alto runs with a pack in that drive. It downloads the pack as
the Alto has it then, what it wrote included, named as the pack (`xmsmall.dsk`, or the name of the file from the
computer): `DiskPackFile` keeps the Alto's writes in its copy of the image, never in its file, so `packImage(unit)`
(embind) asks `DiskPackImage` for that copy in the `.dsk` format (per sector one zero word, then the header, label and
data words, low byte first), and the page saves it with a `Blob` and an `<a download>`. Nothing is kept in the browser:
a reset or a reload goes back to the served or chosen pack, and the downloaded one boots again through From my
computer…. While the canvas holds the pointer, Esc frees it to reach the button.

## Hardware activity

Under the speed line the page shows, once a frame, what the hardware did in that frame. It answers "is it running or
hung?" when the screen shows nothing new. Its lights are an emulator aid: a real Alto has no such lamps.

- **Counting in the core, by Decorators** (`cpp/AltoAlan/activity/`): `CountingTaskSpecificFunctions`,
  `CountingDiskPack` and `CountingAudioSink` implement every method of their interface, pass each call through, and
  count into plain values (`TaskActivity`, `DiskActivity`, `AudioActivity`). No Observer interface, and no call into
  JavaScript per event.
- **Wiring, in the host** (`AltoIIActivity`): it connects a `CountingTaskSpecificFunctions` in place of every task's
  functions but the emulator's (`AltoII::taskSpecificFunctions` answers the connected ones, `AltoII::connect` puts the counter in their place), and loads packs and
  connects the audio sink to the host's `AudioDAC` through their counters. The emulator's functions are built inside `Processor`, so the
  emulator's cycles are the frame's cycles minus the other tasks' counted ones; Processor calls `executing()` once a
  cycle for the executing task, so that is exact (the core acceptance test `AltoIIActivityTest` counts all 16 and gets
  every cycle once). After each frame `AltoAlan_Emscripten` hands `ActivityJSON` to `Module.onAltoActivity` (one call
  a frame) and calls `startFrame()`, the one modifier: every other method is a query.
- **What it shows:**
  - Running / Halted (`AltoIIRunner`).
  - A bar of the frame's cycles by group (emulator, disk = KSEC + KWD, Ethernet, memory refresh = MRT, display = DWT +
    DHT + DVT + CURT, other) and each task's cycles by its microcode name (`MicrocodeNames::task`), the manual's title on
    hover. An unused task appears only when it ran.
  - The emulator's MPC (`Processor::mpc`) and the Nova PC, R6 (`$PC $R6` in AltoCode24.mu; ContrAlto 2's debugger reads
    `R[6]`), in octal; "moving" lights when the PC changed during the frame. Microcode loaded in the control RAM may use
    R6 for something else.
  - DP0 and DP1: read, write and seek lights for the frame, and the cylinder, head and sector of the last word, or
    "no pack". The drive reads every sector that passes under its heads from the pack, so the read light needs the disk
    word task (KWD) to have run too; KWD runs only while the controller transfers words (0 cycles a frame at the idle
    Executive). Write: the drive wrote back a sector. Seek: the heads changed cylinder (a seek reads the sector under
    them at every cylinder it steps through).
  - The DAC's samples per frame.

## Sound

The core's `AudioDAC` hands every word the Alto stores at 177776B to an `AudioSink` (Observer), with no time attached.
`AltoAlan_Emscripten` connects it to an `AudioOutput_Emscripten`, which plays it through Web Audio:

- `ResamplingAudioSink` (Adapter: `AudioSink` -> levels for the audio device) queues the samples in an
  `AudioSampleQueue` and plays them as ContrAlto 2's `SDLAudioSink` does: unsigned 16-bit mono at 13 kHz
  (`SAMPLES_PER_SECOND`), 100000B is silence; when the Alto has written no more, it repeats the last sample (silence
  before the first). `nextLevel()` gives one frame of the device, a float in [-1, 1): it holds each sample for as
  many of the device's frames as 13 kHz takes (13 samples in 48 frames at 48 kHz). A sample-and-hold, as a DAC holds
  its word, with an integer phase, so it never drifts.
- The queue keeps the newest half second (6500 samples): when the Alto writes faster than the device plays, the oldest
  sample is dropped, so the sound never lags more than 0.5 s.
- `AudioOutput_Emscripten` opens an `AudioContext` at the device's rate and a `ScriptProcessorNode` of 2048 frames,
  one channel, connected to its destination; its `onaudioprocess` (`EM_JS`) asks the wasm for each block
  (`render(frames)`) and copies it from `HEAPF32`. Browsers start an `AudioContext` only after a user gesture: the
  page starts the Alto by itself, so a `pointerdown` or `keydown` anywhere in the page resumes it.
- The node runs on the main thread, with the emulator, between its frames: no shared memory, no locks, no
  cross-origin isolation headers. An `AudioWorklet` would run on the audio thread and need a `SharedArrayBuffer` ring
  (COOP/COEP headers) or messages; `ScriptProcessorNode` is deprecated but every browser still plays it. The emulator
  runs at the same speed with it (about 5.8 Mcycles/s in headless Chrome, before and after).

Why the queue and the resampling are in the host, not in the core (`cpp/AltoAlan/audio`): the core emulates the Alto,
and the DAC's samples are all of its sound; a device rate exists only on the host. Web Audio is the only host that
must convert the rate itself: an SDL host opens its device at 13 kHz and lets SDL convert, as ContrAlto 2 does, and
Java Sound plays 13 kHz lines. In the host they are plain C++, tested natively and in Chrome, free of Babel's limits.
If an SDL or Java host needs the bounded queue, `AudioSampleQueue` can move to the core then.
