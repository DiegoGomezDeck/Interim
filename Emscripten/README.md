# Interim for the browser (Emscripten)

The Interim core (`cpp/Interim`) and its file Adapters (`cpp/InterimPlatform`) compiled to WebAssembly with a host
that draws the Alto screen on a plain HTML `<canvas>` and feeds the browser's keyboard and mouse to the core's
`InputDevices`. No SDL, no WebGL.
This folder is outside `cpp/`, so Babel never converts it.

## Layout (after g3m's `Emscripten/`)

- `../cpp/InterimShared/`: the runs every host and the Java SDK share (`Run`, `RunJSON`, `RunCatalogue`,
  `RunSelection`, `RunText`), tested natively by `cpp/InterimTests` (`src/shared/`) and in Chrome by this folder's
  doctest suite.
- `../cpp/InterimHost/`: the host code every host shares (web, iOS, Java), plain C++ with no browser API, tested
  natively by `cpp/InterimTests` (`src/host/`) and in Chrome by this folder's doctest suite (see its README):
  - `AltoScreen` (interface) and `FrameBufferScreen` (its Adapter over the core's `FrameBuffer`): all the host
    knows of the display. `ScreenRGBA`: an `AltoScreen` as canvas RGBA bytes.
  - `RealTimePacer`: the cycles of a browser frame, those a real Alto runs (5,880,000 a second, one every 170.068 ns) in the time since the
    previous frame, so the Alto runs at real time whatever the display's refresh rate (60, 120, 144 Hz...). It carries
    the fraction of a cycle to the next frame, so it never drifts. The first frame starts the clock and runs no cycles.
    A frame runs at most 50 ms of cycles (three 60 Hz frames): after a hidden tab (no frames for seconds) or a slow
    frame, the Alto falls behind instead of running a burst to catch up, and owes nothing for the time beyond.
  - `SpeedMeter`, `Speed`, `SpeedText`: once a second, the cycles per second, the ratio to a real Alto (one cycle every
    170.068 ns) and the time a frame took to run and draw, shown under the canvas as
    `5.9 Mcycles/s · 1.00× real time · 8.6 ms/frame`. The `RealTimePacer` caps the run at real time, so the frame time
    against the refresh (16.7 ms at 60 Hz) tells how much faster the emulator could run. The line turns light red
    (`#f66`) when the emulator runs below real time: when the ratio it shows, to two decimals, is below 1.00×
    (`Speed::isBelowRealTime`). The second runs from frame start to frame start, the clock `RealTimePacer` paces by,
    so a frame taking longer than another never reads below real time.
  - `StampedSample`, `AudioSampleQueue`, `PlaybackClock`, `ResamplingAudioSink`: the Alto's sound (see "Sound" below).
  - `AltoHardwareActivity`, `DiabloLights`, `ActivityJSON`: the hardware activity panel (see "Hardware activity" below).
  - `SystemName`: the Alto a run names, `Alto I` or `Alto II XM`, as the core's `AltoSystem` (`AltoISystem`,
    `AltoIIXMSystem`), the Abstract Factory of its parts: its microcode and constant PROMs (`AltoIMicrocodePROMs`, the
    v23 PROMs, or `AltoIIMicrocodePROMs`), its `SystemType` that the core's `Alto` builds its `AltoHardware` with, a
    new main memory (`AltoIMainMemory`, 64K, or `XMMainMemory`) and the ContrAlto 2 ROM folder of its PROM files
    (`AltoI` or `AltoII`); any other system is refused with the systems it knows.
  - `ControlRAMSize`: the control RAM a run names, `1K` or `3K`, as the core's `ControlMemoryConfiguration` (the
    Strategy `OneKRAMConfiguration` or `ThreeKRAMConfiguration`) that `Interim_Emscripten`'s session builds its `Alto` with;
    any other size is refused with the sizes it knows.
- `InterimEmscripten/InterimEmscripten/`: the browser host. Files named `*_Emscripten.cpp` use Emscripten's APIs; the
  rest is plain C++ in the browser's own terms, tested natively and in Chrome (`test/unit/`).
  - `KeyboardEventCodes`: browser codes to `AltoKey` and `KeysetKey`. The browser's mouse buttons go to `MouseButton`
    through `MouseEventButtons`, in `cpp/InterimHost`.
  - `PasteShortcut`: whether a keydown is the paste shortcut, Cmd+V on an Apple platform (`navigator.platform`),
    Ctrl+V elsewhere, by the V the key types in the user's layout.
  - `BrowserInput`: a browser's keyboard and mouse events, by their `code`, `key` and `button`, on the Alto a
    `RoomFocus` focuses: the Alto key or keyset key of a code (`KeyboardEventCodes`), the Alto mouse button of a
    button (`MouseEventButtons`), a move, a pasted text; each event answers whether it took it, and `isPaste` tells
    the platform's paste shortcut (`PasteShortcut`), which it leaves to the browser. `InputDevices_Emscripten` hands
    it the events of the page's element.
  - `MonospaceConsoleText`: a text as one `console.log` format, `%c` and its `%` signs doubled, with the monospace style
    that keeps its columns.
  - `FetchedRunFolder`: the `RunFolder` of the run files the launcher fetched, each named with its folder
    (`runs/games.json`), so a `RunCatalogue` reads them and says what is wrong with one as `alto.html` does.
  - `LauncherRuns_Emscripten`: embind's `LauncherRuns`, the runs of the launcher: a `RunCatalogue` of a
    `FetchedRunFolder` and its `RunSelection` without the runs on the UDP cable, which the web cannot run; `runs()` as
    the pages' objects, `shown()` the catalogue indexes of the
    rows shown, featured or all, `toggle()`, `toggleTitle()` and `problems()`.
  - `LauncherRooms_Emscripten`: embind's `LauncherRooms`, the rooms of the launcher: a `RoomCatalogue`
    (`cpp/InterimHost`) of the fetched room files; `rooms()` as the launcher's objects (file,
    name, description, the details `RoomText` gives: the number of Altos, then each label, and the screenshot of the
    room) and `problems()`.
  - `Credits_Emscripten`: embind's `credits`, the `introduction` and the `list` of `Credits` (`cpp/InterimHost`) as the
    launcher's objects (name, contribution and link).
  - `HelpText_Emscripten`: embind's `helpSections` and `helpHTML`, a text of `resources/help/` with its shared sections and the labels of the room's Altos as the HTML of the panel (`HelpText` of InterimHost)
  - `MarkedTextElement_Emscripten`: embind's `showMarkedText`, a run's description, help or command in an element of
    either page, as `MarkedText` (`cpp/InterimHost`) splits it: its commands, between backticks, in `<code>`, the rest
    as text nodes, never HTML.
  - `RunObject_Emscripten`: a `Run` as the JavaScript object the pages show (its fields with the defaults `RunJSON`
    gives, each command's `label`, `text` and `typed()`, and each Trident pack's `name` and whether it is `blank`, one
    `BlankTridentPack` names, which is not fetched), or the `problem` that kept `RunJSON` from reading it, or
    that keeps the web from running it: a run on the UDP cable, as a browser has no UDP.
  - `Display_Emscripten`, `InputDevices_Emscripten`, `AudioOutput_Emscripten`, `InterimMachine_Emscripten` (one Alto
    of the page: its PROMs, read from the PROM folder, the `RunSession` of `cpp/InterimPlatform` that runs its `Run` with
    the packs at the run's paths, and the `InterimSessionHost` Adapter of it, as `Interim_iOS`'s machines are; it knows
    its index in the room and passes it first to `Module.onAltoSpeed`, `onAltoActivity`, `onAltoPagePrinted` and
    `onAltoHalted`, and its halt stops only it; a `FocusableMachine`), `Interim_Emscripten` (the Facade a page starts
    with a `Room`, the id of the element its input listens on and one canvas id for each Alto: `alto.html`'s run as a
    room of one on its one canvas; one `InterimMachine_Emscripten` for each machine of the room, those that have not
    halted stepped through `MachineTurns` from the browser's main loop, which it cancels once every Alto has halted,
    and the host's audio
    output and input, which a `RoomFocus` gives to the focused Alto). `InputDevices_Emscripten` asks the `RoomFocus` for the focused Alto's `PacedInput` at each event and
    hands a mousemove's movement to its `MouseHand` (`cpp/Interim`), which turns the core's `AIMMouse` count by
    count as the session runs the Alto through it. A machine shows its frames on the `MachineDisplay` its
    `MachineDisplays` (Abstract Factory) makes: `CanvasDisplays_Emscripten`, a `Display_Emscripten` on its canvas, or,
    in a Web Worker, `PostedDisplays_Emscripten`, a `PostedDisplay_Emscripten` that posts each frame to the page.
  - `RoomPage_Emscripten` (`room.html`'s room: its `RoomStage`, the pinches of its touch screen and trackpad, its lanes, the page's speaker, a `MachineFocus` that
    tells the page which Alto is focused) and `LaneWorker_Emscripten` (the Facade of one lane of a room in a Web
    Worker: its machines, a `RoomFocus` over them whose speaker is an `AudioSampleBatch`, their `BrowserInput`, their
    `MachineTurns` stepped from the Worker's main loop, and the cycles and sound it posts to the page each frame); see
    "Rooms".
- `InterimAppEmscripten/`: `main.cpp` (embind `startAlto`; for `room.html` `readRoom`, a room file read by `RoomJSON`
  as its name, description, help, runs (as `readRun` gives one), labels and snapshots, or its `problem`, `startRoom`, which makes its `RoomPage_Emscripten`,
  `resizeRoom` (the place of `#roomScreens` and the window in window coordinates, and the device pixel ratio), `roomPlacement` (which Alto is
  focused, whether it is alone, whether the titles are turned, and for each Alto whether it shows and where its screen and title go), `roomCard` (where a card of a size goes for an Alto),
  `roomLanes`, `snapshotRefusal` (why a snapshot does not open in the room, or nothing), `tapRoom`, `focusRoom`, `toggleRoomAlone`, `beginRoomPinch`, `pinchRoom` and `turnRoomWheel` (they answer whether the pinch changed the view), `showRoomOverview`, `roomFocused`
  (-1 in the overview), `playRoomSound`, `takesKey`, `takesMouseButton` and `isPasteShortcut`; for `room-worker.js`
  `startLane` and `startLaneFromSnapshot`, which start one lane of the room in a Web Worker (`LaneWorker_Emscripten`), and `laneFocus`,
  `laneKeyDown`, `laneKeyUp`, `laneMouseDown`, `laneMouseUp`, `laneMouseMoved`, `laneTouchBegan`, `laneTouchMoved`, `laneTouchEnded`, `laneTouchCancelled` and `lanePaste`; `systemPROMs`, `packImage`, `typeOnAlto`, which pastes a text on the running Alto,
  and `readRun`, a run file read by `RunJSON` as the object `RunObject_Emscripten` makes of the `Run`, or its
  `problem`, so `alto.html` keeps no copy of the run format; logs the `AltoBanner` as one monospace message
  to the console, on a page, not in a Worker), `html/index.html` (the launcher, the root of the site, which loads the same wasm to read the runs),
  `html/alto.html` (the page that runs the Alto; its canvas shows `html/splash.png`, the iOS launch splash, pixelated,
  until the first `Module.onAltoActivity`, the first frame, and keeps it when the Alto cannot start; the page around it is
  plain black, or the `backgroundColor` of the run in `alto.html` and of the room in `room.html`, so no dither blurs the edges of the Alto screen), `html/interim.css` (the dark look both pages share, the launcher on the
  Smalltalk desktop: the 50% black and white dither, a 2 by 2 PNG drawn pixelated with one CSS pixel per check, the
  size of an Alto pixel on the canvas: one device pixel at 1x, 2 by 2 at 2x, and still black and white at 1.25x, where
  checks of 1 and 2 device pixels alternate (a CSS gradient turns gray there); the root draws it, the body draws its
  images smooth, and texts outside a panel sit on a `.caption`; a `<code>` too long for its line, as a long command, wraps, anywhere if it must,
  so no text scrolls the page sideways),
  `html/favicon.ico` and
  `html/icons/` (the Interim icons both pages link: PNGs of 16, 32, 48, 192 and 512 pixels and the 180 pixel
  apple-touch-icon), `html/room.html` (the page of a room) and `html/room-worker.js` (the Web Worker of each lane of a room, see "Rooms"); the build copies
  `resources/runs/` (the run files), `resources/rooms/` (the room files) and `resources/help/` (their helps, as `help/`), which every host reads, next to the page, and writes
  `runs/index.json` and `rooms/index.json` with `tools/list-runs.sh` (see "Runs").
- `test/unit/`: doctest suite of the plain C++ host, built with the shared host's tests (`cpp/InterimTests/src/host/`). `test/browser/`: test programs (display, input, audio, alto: a deleted `Interim_Emscripten` requests no more frames, one whose Alto halts tells the page once and requests no more, and in a room of two the second Alto runs on after the first halts). `test/runner/` builds
  `interim-browser-tests`, a native C++ program that drives headless Chrome through chromedriver and WebKit through
  `WebKitWebDriver` with the W3C WebDriver protocol, and Chrome's DevTools commands through chromedriver; it runs both in
  headless Chrome, the doctest suite with the PROMs and xmsmall.dsk fetched into its MEMFS, so it boots xmsmall.dsk
  too when the checkout has them. With them it also boots xmsmall.dsk in the page on 30, 60, 144 and 240 Hz displays
  (`requestAnimationFrame` at the next refresh of an emulated display; 60 Hz is headless Chrome's own) and checks that
  it runs at real time, 0.85..1.05× a real Alto's cycles per second (a debug build, too slow for real time, only no
  faster than 1.05×). It checks that the speed line is light red, `rgb(255, 102, 102)`, only when the ratio it shows is
  below 1.00×, and that it is light red on a 10 Hz display, where a frame runs at most 50 ms of cycles, so the Alto runs
  at half speed. It checks the page's runs and drives (see "Runs"), runs served by a route when no committed one fits:
  with the resources, `runs/xmsmall.json`, `run`, a run with drive1, with no pack in drive 0, a missing pack, a reset per
  drive change, a pack and a run from the computer through the file chooser, Smalltalk-80 with the 3K control RAM (and
  not with 1K) when `restricted/disks/diablo/good/` has the packs; with the Alto I PROMs and `music.dsk`, a run of the
  Alto I fetches `ROM/AltoI/` and boots, and `runs/music.json` plays its music (DAC samples) when the test types what
  its help says; with or without them, no run, a missing or wrong run, missing
  PROMs, Alto II XM or Alto I, or `ROM/ACSOURCE.OLD` (answered 404 by a route), the drives, the buttons disabled until the runtime is ready, the
  launcher, its rooms before its runs, the screenshot of their first Alto and the problem of a wrong room, `room.html` (every Alto of the room started in
  the overview, each in a Web Worker of its own whose frames the page draws, a click focusing an Alto and the Overview button going back, a ? typed on the focused Alto, the panel with the help of a room, of a run and of a room with none, beside the room or over it, and the command of a step typed on its Alto, each Alto's title and the card it opens with its description, speed, hardware activity, drives, printed sheets, screenshot, help and commands, a run and a room opened from the computer, a run in a phone, the command typed on it only, one Alto alone, a stop for each pinch on the trackpad and with two fingers, the Altos moving to their places, or at once with reduced motion, which every other check asks for, the screens at whole device pixels when there is room for less than a tenth above them, the focused music Alto heard and no other, the problem of a wrong room, the choice between starting from scratch and a snapshot, and `SetTime` on the `time-server` room opened from its snapshot, when it is there; alone, with the speed checks, each of the three Altos of `smalltalks.json` at real time, and the one of `runs/xmsmall.json`, which starts focused, with the keyboard and no Overview button), its featured runs and Show all runs, and its Open run…, Download pack (see "Download pack"), the screenshots (see "Screenshot"; the launcher's
  thumbnail is a PNG served by a route).
  `interim-browser-tests` serves the checkout's `restricted/` under the page, as `serve-wasm.sh` does.
  It runs its independent checks one a core at a time, each in a browser session of its own (`INTERIM_CONCURRENT_CHECKS` sets
  how many), the Smalltalk-80 runs and the music run, the longest, first, then alone those that measure the page's speed, and writes every
  line in the same order either way.
  A file a check chooses in the page is a copy with the same name in a temporary folder of the runner, kept until the page
  closes. In docker on a Mac, Chromium failed with `NotReadableError` on the files chosen from the checkout and read
  those of the container's own temporary folder: the likely cause, not confirmed, is that the checkout is mounted from
  macOS.

## Build, test, run

From the repository root, with `CONTAINER_RUNTIME=docker` (the emscripten/emsdk:6.0.12 image, and the image of
`test/runner/Dockerfile`: Debian's Chromium, chromedriver, WebKitGTK's driver, Xvfb and clang) or with a local emsdk
(`em++` on the PATH), clang++ with libc++, Chrome and chromedriver (`CHROMIUM_EXECUTABLE` and `CHROMEDRIVER` name
others):

```
./build-wasm.sh MODE=release        # build/InterimEmscripten/release/app/
./test-wasm.sh                      # unit and browser tests in headless Chrome (release; or debug)
./serve-wasm.sh                     # http://127.0.0.1:8000/ lists the runs
make -C Emscripten unit-test PLATFORM=native MODE=release      # the host's unit tests with clang++
```

A click on the canvas locks the pointer to it (Escape unlocks it): the Alto takes the mouse's relative motion, so only
with the pointer locked does the Alto cursor follow it to every edge of the screen.

The left, middle and right buttons are the Alto's RED, YELLOW and BLUE. An Option+click (Alt+click outside a Mac) of
the left button is YELLOW, so a trackpad or a one- or two-button mouse gives all three: the button stays YELLOW until
the click's release, even when Option is let go first. The Mouse panel beside the screen says so for every run.

On a touch screen the Alto screen is a trackpad (`Trackpad`, in `cpp/InterimHost`): a finger dragged anywhere on it
moves the cursor from where it is, as far over the screen as the finger goes, and a tap clicks RED where the cursor is.
A tap while RED is held already clicks nothing, so RED stays down until its button is let go.
The page neither scrolls nor makes mouse events of those touches, so a tap does not lock the pointer; the Mouse panel
tells a touch screen this instead of the buttons. In a room only the focused Alto takes the finger, through its Web
Worker: a tap on an Alto of the overview, or on a thumbnail, focuses it and does not click on it.

A touch screen, `(hover: none) and (pointer: coarse)`, also shows the buttons RED, YELLOW and BLUE
(`html/mouse-buttons.js`, shared by `alto.html` and `room.html`), below the Alto screen or, in a window at most 500 px
tall, beside it. Each holds its mouse button from the touch until the last finger on it lifts, so one finger holds a
button while another drags, to select or to choose in a menu: `Module.pressMouseButton` and `releaseMouseButton` in a
run, the Web Worker's `mouseDown` and `mouseUp` in a room, where they are the focused Alto's and are disabled in the
overview.

`InputDevices_Emscripten` hands every key, mouse button and keyset key event to the core's `InputPacer`, through the
`PacedInput` (in `cpp/Interim`) of the focused Alto, which `Alto::run` elapses by the cycles it runs. When a room's focus moves, the Alto that loses it has every key, mouse button and keyset key the host held down released, paced the same way. The Alto has no input latches: software reads UTILIN (177030B)
and KBDAD (177034B-177037B) when it likes, and the Alto OS keyboard handler takes one key transition per 60 Hz field.
So the `InputPacer` applies one change at a time, each held before the next: a key two fields of 98000 cycles, a mouse
button or a keyset key six, as Smalltalk-76 reads the buttons up to four fields apart and the keyset shares UTILIN with them. A change after a longer pause applies at once. A press and release that both come between two frames (a quick click, a synthetic
keydown and keyup in one JavaScript task) reach the Alto. The browser tests type a `?` in the Executive that way.

Cmd+V on a Mac, Ctrl+V elsewhere, types the clipboard's text into the Alto while the canvas has the focus (a click on
it gives it). The shortcut's keydown is left to the browser, neither pressed on the Alto nor prevented, so the browser
fires its `paste` event on the canvas; `InputDevices_Emscripten` takes the event's `text/plain` (no permission asked)
and hands it to the `PacedInput`'s `PastedText`, which types it through the `InputPacer` as each frame elapses: each
character's key down and up, with SHIFT_RIGHT down around it when the character is shifted, one change each two
fields, about 15 characters a second, half that for shifted ones. `KeyboardCharacters` gives each character its key
from the Alto OS's own table; a carriage return, a line feed or both type RETURN, a tab TAB, and characters the Alto
keyboard cannot type (other control characters, anything outside ASCII) are skipped. While the user holds a key down
the paste waits, so the CTRL of Ctrl+V or a held shift does not change the characters; a key the user presses goes in
between two pasted characters. A new paste goes after the one typing. On a Mac, Ctrl+V stays the Alto's control-V.
The browser tests type a line key by key at the Executive, paste the same line with `ControlOrMeta+V` and check the
screen shows both alike.

The page and the test programs link with `-sDYNAMIC_EXECUTION=0`: embind and emval build their invokers as closures,
not with `new Function`, so the page compiles no JavaScript at run time and all of it is in its files, where Safari
shows each error with its file and line; the browser tests check it in Chrome and in WebKit.

The browser tests also run every script the page compiled (inline scripts and handlers, the glue, any function built
with `new Function`) through JavaScriptCore's `checkSyntax`, Safari's engine, when `jsc` is on the PATH
(`JSC_EXECUTABLE` names another; on Linux `apt-get install libjavascriptcoregtk-bin`); without it the check is skipped.

They also open `alto.html` and `room.html` in WebKit itself, WebKitGTK's MiniBrowser driven by `WebKitWebDriver`, boot `runs/xmsmall.json` in each
and fail on any error a page throws, when they are installed (on Linux `apt-get install webkit2gtk-driver xvfb`;
`WEBKIT_WEBDRIVER` and `WEBKIT_MINIBROWSER` name others; with no `DISPLAY` they start `Xvfb`); otherwise that check is skipped.

The ROMs and disks are never built in: `serve-wasm.sh` links the checkout's `resources/restricted` into the served
build folder as `restricted/`.

## Runs

A run names what the Alto runs. It is a JSON file, which both pages read with the C++ of `cpp/InterimShared`, as the
iOS app does: `alto.html` with `RunJSON`, through the wasm's `readRun`, and the launcher with `RunCatalogue` and
`RunSelection`, through the wasm's `LauncherRuns`:

```
{"name": "Smalltalk-80 (maststlk)", "description": "Smalltalk-80 (needs the 3K control RAM)", "help": "At the Executive type: `altost80 altost80feb8.im` · Mouse: left RED, middle or Option+click (Alt+click) YELLOW, right BLUE.", "screenshot": "screenshots/st80-maststlk.png", "controlRAM": "3K", "drive0": "disks/diablo/good/maststlk.dsk", "drive1": null}
```

- `name`: shown in the header of `alto.html` and as the title of its card in the launcher.
- `description`, `help`: optional, one line each: what the run is, and what the user can type at the Executive. Shown
  under the header of `alto.html` and in the run's card in the launcher; nothing is shown when absent. The page
  never types the help: the user does. A command between backticks (`` `resume xmsmall.boot` ``) shows in monospace,
  without them; the rest is plain text, never HTML.
- `screenshot`: optional, a PNG of the run's screen, path relative to `restricted/`. The launcher shows it as the
  thumbnail on top of the run's card; No screenshot when absent, not saved or when it cannot be fetched. The launcher
  asks only for the screenshots listed in the page's `screenshots.json`, which `./serve-wasm.sh` writes at start from
  `resources/restricted/screenshots/` (`tools/list-screenshots.sh`, every PNG there, a room's as a run's), so a run with
  no saved screenshot causes no 404.
  A screenshot of Xerox software is restricted material, so it is never committed: it lives in
  `resources/restricted/`, which git ignores, and `./fetch-resources.sh` keeps `screenshots/` there.
  Each committed run names `screenshots/<run>.png`.
- `system`: `"Alto II XM"`, the default when absent, or `"Alto I"`, which the Smalltalk-72 Music System needs.
  Explicit, never guessed from the pack. Shown next to the name and in the launcher.
- `controlRAM`: `"1K"`, the Alto II's standard control RAM and the default when absent, or `"3K"`, the 3K RAM option
  Smalltalk-80 needs. Explicit, never guessed from the pack.
- `hostAddress`: optional, the Ethernet host address of the run's Alto, the one wired on its backplane that RSNF reads
  (Hardware Manual 3.4, 7.1), as a string of 1 to 3 octal digits, as the manual writes it: `"123"` is 123B.
  `"42"` (42B, ContrAlto's default) when absent. From `"1"` to `"375"`: 0 is broadcast, 376B diagnostics and 377B
  Ethernet booting, so they are refused, as are numbers, other strings and null, saying
  `the run runs/x.json says hostAddress "0": it is the Alto's Ethernet host address in octal, "1" to "375"`.
  Two Altos on one cable need different addresses.
- `ethernet`: optional, the cable the run's Alto's Ethernet is plugged into: `"none"`, the default when absent, or
  `"udp"`, ContrAlto 2's UDP cable (one broadcast datagram per packet on port 42424 of a subnet), which only the
  native `./alto-run.sh` plugs into. A browser has no UDP, so the page refuses a `"udp"` run, saying
  `the run runs/x.json says ethernet "udp": a browser has no UDP, so the web cannot plug its Alto into the UDP cable`,
  and the launcher leaves it out; the iOS app plugs it into its cable of unicast links to the other iOS Interims (iOS/README.md, Ethernet). Any other value is refused: `it is "none" or "udp"`.
- `backgroundColor`: optional, the color of the page around the run's Alto, as `"#24483e"`: a # and six hexadecimal digits,
  red, green and blue. Black when absent. Any other value is a problem, which `alto.html` and the iOS app say as for the
  other fields: `the run runs/x.json says backgroundColor "green": it is a color written "#rrggbb", in hexadecimal`.
  The launcher paints the run's card with it, its texts dark on a light color (`BackgroundColor::isLight`); a run in
  black, said or not, keeps the plain card. A room shows its own, not those of its runs.
- `backgroundImage`: optional, an image behind the run's Alto, over its `backgroundColor`, shown as it is: the path of a
  JPEG or PNG in `backgrounds/` (`html/backgrounds/`, in git and published: ours, or with a licence that lets us) or in
  `restricted/` (`resources/restricted/`, never in git nor published), as `"restricted/backgrounds/byte-1981-08.jpg"`.
  Any other value is refused. An image that is missing leaves the color. Over an image the panels have a black border, as thick as the blue one of the screen in focus. A room shows its own, not those of its runs.
- `backgroundFit`: optional, how the image takes the page: `"fill"`, the default, covers it and may cut the image;
  `"fit"` shows it whole; `"tile"` repeats it at its own size. Any other value is refused.
- `backgroundCredit`: optional, whose the image is and its licence, a text the side panel shows.
- `snapshots`: optional, read when the file is opened as a room of one Alto: see [Rooms](#rooms).
- `drive0`, `drive1`: the packs of DP0 and DP1, paths relative to `restricted/` (the folder `serve-wasm.sh` links next
  to the page), or `null` for no pack. `drive0` must be there; `drive1` may be left out.
- `trident0` ... `trident7`: optional, the packs of the Trident drives: a `.dsk80` (T-80) or `.dsk300` (T-300) image
  relative to `restricted/`, `"blank T-80"` or `"blank T-300"` for a blank pack made in memory, as ContrAlto 2's New
  Trident, or `null` for an empty drive. A run that names any of them has a Trident board (TriCon) with 8 drives; a
  run that names none has no board, as the standard Alto. `alto.html` fetches `<pack>.gz`, the image compressed with
  gzip, which `./serve-wasm.sh` writes next to each Trident pack of `resources/restricted/` (again when the pack is
  newer), and `TridentPackFile` reads it with zlib: a T-300 pack travels in 15 MB instead of 289 MB, and holds in memory
  only its headers, labels and the data records that are not all 0 (spruce-server.dsk300: 45 MB). The status says
  `Trident 0: disks/trident/spruce-server.dsk300.` for each drive with a pack. What the Alto writes on a Trident pack
  lasts until the next reset: there is no Download pack for them yet. Any other value is a problem:
  `the run runs/x.json says trident2 true: it names a Trident pack, or null`.
- `featured`: optional, `true` for a run the launcher and the iOS app's list show before the user asks for all of them;
  `false` when absent. Any other value is a problem: the launcher and the iOS app leave the run out and say
  `the run runs/x.json says featured "yes": it is true or false`, and `alto.html` does not start it, saying the same.
- `commands`: optional, a list of alternatives the user may type, each `{"label": "Start Smalltalk-76", "text":
  "resume xmsmall.boot"}`, both strings and not empty; none when absent. `alto.html` shows them in a Commands panel
  beside the screen: one as its label and a button `Type resume xmsmall.boot`, several as a list to choose one from, by
  label, and the button with the text of the one chosen. The button, enabled while an Alto runs, types the text and
  RETURN through the paste (`typeOnAlto`, `PastedText`) and gives the screen the keyboard back. The user presses it
  when the Alto is ready for it: the page never types by itself, nor tells whether the Alto is ready. Other values are a
  problem, which `alto.html` and the iOS app say as for the other fields:
  `the run runs/x.json says commands "?": it is a list of commands, each with a label and a text` or
  `the run runs/x.json has command 2 without a label or a text: a command has both, as strings`. A key of a command
  other than `label` and `text` is ignored. Each committed run whose help names the commands that start its program
  gives them, and only them. A text that ends in a backquote, as the Smalltalk-72 lines of `animation` do, types
  Shift+LF before the RETURN: LF runs a Smalltalk-72 line, RETURN only starts a new one. The help names such a
  command without its backquote.
  The games runs (`games`, `allgames`, `gamesb`, `clark-games`) give one command per game or demo on their pack, as
  `dsk-ls.sh` lists it: its name, as `Chess`, or `BootFrom AstroRoids.boot` for a `.boot` file (Executive User's
  Guide, `BootFrom.~`).

A run file only names files, so the runs are committed in `resources/runs/`:

| Run | System | Control RAM | Drive 0 | At the Executive |
|---|---|---|---|---|
| `xmsmall.json` | Alto II XM | 1K | `contralto2/Disks/xmsmall.dsk` | `resume xmsmall.boot` for Smalltalk-76, then the demos shown to Steve Jobs in 1979, typed in the Classes window's bottom pane and run with doit |
| `games.json`, `diag.json`, `bcpl.json`, `nonprog.json`, `bravox54.json` | Alto II XM | 1K | `contralto2/Disks/<name>.dsk` | |
| `animation.json` | Alto I | 1K | `contralto2/Disks/animation.dsk` | the date `12/18 1200`, `@a`, then `resume asmall.sv` for Smalltalk-72 |
| `music.json` | Alto I | 1K | `contralto2/Disks/music.dsk` | the date `12/18 1200`, `@hh`, `resume hh.sv2`, then `hh p` and LF (Down arrow) in Smalltalk-72 |
| `st80-maststlk.json` | Alto II XM | 3K | `disks/diablo/good/maststlk.dsk` | `altost80 altost80feb8.im` |
| `st80-asprstlk.json` | Alto II XM | 3K | `disks/diablo/good/asprstlk.dsk` | `fillram;d80load alto.im` |
| `st80-st80src.json` | Alto II XM | 3K | `disks/diablo/good/st80src.dsk` | `fillram;alto80load alto.im`, or `fillram;alto80load snapshot.im` for its 19-Jan-1981 snapshot |
| `allgames.json`, `gamesb.json`, `clark-games.json`, `josh.json`, `gsl.json`, `experimental.json`, `os20.16.empty.json`, `st76.json`, `tdisk4.json`, `tdisk8.json`, `diags.json`, `spruce-server.json` | Alto II XM | 1K | `disks/diablo/good/<pack>.dsk` | |
| `bcplprog.json`, `nonprog-bfs.json`, `bravox-bfs.json`, `mesaprog.json`, `proofreader.json`, `ifs.json`, `boggsifsscavdisk.json`, `onedisklily.json` | Alto II XM | 1K | `disks/diablo/good/<pack>.dsk`, converted from the CHM copydisks | |
| `st76boot.json`, `st76experiment.json`, `os12.5.empty.json` | Alto II XM | 1K | `disks/diablo/repaired/<pack>.dsk` | |
| `st80.json` | Alto II XM | 1K | `disks/diablo/good/st80.dsk` | `resume small.boot` |
| `animbkup.json` | Alto II XM | 1K | `disks/diablo/good/animbkup.dsk` | the date and time, `12/18 1300`, then `?` |
| `bravox.json` | Alto II XM | 1K | `disks/diablo/good/bravox.dsk` | Bravo X starts by itself |
| `spruce-server-trident.json` | Alto II XM | 1K | `disks/diablo/good/spruce-server.dsk`, Trident 0 `disks/trident/spruce-server.dsk300` | `spruce`: Spruce Server 11.2 shows its banner and goes back to the Executive, as on ContrAlto 2 |
| `ifs-trident.json`, `trident-blank.json` | Alto II XM | 1K | `disks/diablo/good/IFS.dsk`, Trident 0 a blank T-80 or a blank T-300 | `tfu certify 1` and `ok`, `tfu erase` and `ok`, `tfu directory` |
| `ivy.json` | Alto II XM | 1K | `disks/diablo/good/IFS.dsk`, Trident 0 `disks/trident/ivy.dsk300`, which `./build-ivy-pack.sh` builds | `SetTime/mz` with a date of 1984, then `IFS`: the file and mail server Ivy, host 3 |
| `spruce-server-two-packs.json` | Alto II XM | 1K | `disks/diablo/good/spruce-server-1.dsk`, drive 1 `spruce-server-2.dsk` | |
| `spruce-print.json`, `orbittest.json` | Alto II XM | 1K | `disks/diablo/good/spruce-server-1.dsk`, drive 1 `spruce-server-2.dsk`; `"printer": "dover"`: the Orbit board and a Dover | `Spruce print align.press`; `orbittest`, then a test number |
| `johnsson-3kramtest.json` | Alto II XM | 1K | `disks/diablo/good/Johnsson-3KRamTest-DP0.dsk`, drive 1 `Johnsson-3KRamTest-DP1.dsk`, converted together from the CHM copydisks of one file system | |
| `mesa5.json` | Alto II XM | 1K | `disks/diablo/good/Mesa5-DP0.dsk44`, drive 1 `Mesa5-DP1.dsk44`, Diablo 44, split by drive from the CHM copydisk of one file system on two drives | |
| `xmst76.json`, `diablo44-blank.json` | Alto II XM | 1K | `disks/diablo/good/<pack>.dsk44`, Diablo 44 | `resume xmsmall.boot` for Smalltalk-76 |
| `st76-boots.json` | Alto II XM | 1K | `disks/diablo/good/st76-boots.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the CHM boot files `QuickSilver.boot`, `calendar.boot` and `xmcalendar.boot` | |
| `alto-boots.json` | Alto II XM | 1K | `disks/diablo/good/alto-boots.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the 45 loose CHM Alto boot files that no other pack has, most of them from `Io/Murray` | |
| `netboot-games.json` | Alto II XM | 1K | `disks/diablo/good/netboot-games.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the 9 boot files of bitsavers' `Alto_Netboot_Files.zip` that `BootFrom` starts, 1000 to 1016 but MazeWar 1006 and Polish Pong 1017, which show a blank screen | |
| `st80-dec80.json` | Alto II XM | 1K | `disks/diablo/good/st80-dec80.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the files of the CHM copydisk `Smalltalk14.bfs`, a 14-sector pack on two drives | |
| `mesa6.json` | Alto II XM | 1K | `disks/diablo/good/mesa6.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the files of the CHM copydisk `Mesa6-14.bfs`, a 14-sector pack on one drive | |
| `gateway.json` | Alto II XM | 3K | `disks/diablo/good/gateway.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk`, the Mesa Alto Gateway's `Gateway.image` of `Ibis/AltoGateway/Fixed`, `RunMesa.run` and `MesaFont.strike` of `MesaProg.dsk`, `InstallSwat.run`, the 43 Alto boot files of `Io/Murray` and the parameter file `tools/gateway-pack/NewGateway.txt` and the names it answers, `tools/gateway-pack/Pup-Network.directory`; its `hostAddress` is 1, the host the parameter file gives | |
| `cable-diag.json` | Alto II XM | 1K | `contralto2/Disks/diag.dsk` on the UDP cable with no `hostAddress`, so the iOS app asks each device for its station number, for the iOS app only (iOS/README.md, Ethernet) | `Ftp` on both, then on one the other's number and `#`, as `102#`, and `Retrieve DIAG.CM` |

The PROMs always come from `restricted/contralto2/ROM/`: the system's folder (`AltoII/U55`... `C3`, or
`AltoI/00_23.BIN`... `37_23.BIN` and `C0_23.BIN`... `C3_23.BIN`, as `Module.systemPROMs` names them) and the dispatch
PROM it names as `dispatch`: `ACSOURCE.OLD`, the Alto II 2KCTL.U3, for the Alto II XM, and `ACSOURCE.NEW`, the Alto I's DP14,
for the Alto I.

### The URL

`alto.html` reads its URL once and boots by itself, with no Start button. Its only parameter is `run`, the run file
relative to the page:

```
http://127.0.0.1:8000/alto.html?run=runs/st80-maststlk.json
```

With no `run` it boots nothing and fetches nothing: its status says to choose a run in Runs… or to open one with
Open run….

The page fetches the run, then the PROMs, then the packs, and starts the Alto of the run's system with its control RAM.
A run that cannot be fetched, is not JSON, has no `drive0`, names a system other than the Alto I or the Alto II XM or
a control RAM other than 1K or 3K is refused before anything
else is fetched; a missing PROM or pack is named with its folder.

`startAlto` takes the run itself, its file and its text, as `startRoom` takes a room's, and the path of the pack in each
Diablo drive, the run's or one from the computer (`Run::withPacks`). The page writes each pack at its run's path in
MEMFS, one from the computer under `from-your-computer/`, and deletes them once the Alto has read them.

### The launcher

`index.html`, the root of the site (`http://127.0.0.1:8000/`), shows the featured runs (`"featured": true`) as cards
in a grid (one column on a phone), then a Show all runs (N) button (`#runsToggle`) that shows every run, and Show
featured runs to go back; with no featured run it shows every run and no button. A run whose `featured` is not true or
false is left out and its problem shown under the grid (`#runsStatus`), one line a run. A run on the UDP cable
(`"ethernet": "udp"`, which `alto.html` refuses) is left out with nothing said, nor counted (`RunSelection::withoutTheUDPCable`, which `LauncherRuns` asks for):
the iOS app runs it. Each card shows its screenshot
on top (No screenshot until one is saved), its name, its description, its help, and small details: its system, its control RAM and the file name of each pack (the path relative to `restricted/` on hover). A click
anywhere on a card opens `alto.html?run=runs/<file>`. Open run… in its header opens `alto.html` with no run;
`alto.html` links back to it as Runs…. It reads `runs/index.json`, the run files as a JSON array, which the build writes with
`tools/list-runs.sh` from `resources/runs/*.json`: a new run file shows up at the next build, with any server,
and the runs and rooms that no longer exist leave the built page.

### Credits

Credits in the launcher's header (`#openCredits`) goes to the section under the runs (`#credits`) that lists who wrote,
preserved and published the PROMs, packs and manuals: the `Credits` of `cpp/InterimHost`, through the wasm's `credits`,
each with what it gave and its name linked to its site, in a tab of its own.

### Rooms

A room is several Altos at once (`cpp/InterimShared`'s `Room`, read by `RoomJSON` from a file of `resources/rooms/`). Each of
its machines says all of its Alto with the keys of a run file, at least its `drive0`, and its `label`, so a room needs no
other file; one that says a `hostAddress` is on the room's cable:

```json
{"label": "101", "hostAddress": "101", "system": "Alto II XM", "controlRAM": "1K", "drive0": "contralto2/Disks/diag.dsk"}
```

A room, or a run opened as a room of one, may name `snapshots`, the room as it was at one moment, for a user to start
from there:

```json
"snapshots": [{"label": "Gateway ready", "file": "snapshots/time-server.snapshot", "help": "On station 101 type `SetTime`"}]
```

`label` and `file` are required, `help` is optional; `file` is a path relative to `restricted/`, as `drive0` is. One whose
file is not there is not a problem and is not offered: `room.html` asks for the page's `snapshots.json` only when the room
names snapshots, and offers those it lists. `./serve-wasm.sh` writes it at start, every `snapshots/*.snapshot` of
`resources/restricted/` (`tools/list-restricted.sh`), so save them there and start it again.

With one or more, before it fetches any PROM or pack, the page shows where the Altos will be (`#roomChoice`,
`html/start-choice.js`) Start from scratch and each snapshot with its help. With none it asks nothing and starts from
scratch. The snapshot chosen is fetched alone, and the page's `snapshotRefusal` (`RoomSnapshot::refusalFor`) says
whether it opens: one of other hardware, damaged or not fetched is disabled with the reason under it, and the user
chooses again. Then the page fetches the PROMs, not the packs, which the snapshot has inside, and each Worker opens the
Altos of its lane with `startLaneFromSnapshot`, at the cycle they were saved at. The panel shows the help of that
snapshot above the room's. The page types nothing for the user.

The launcher shows the rooms first, under the title Rooms with the short help "Spaces with several Altos" beside it, as
cards over the runs' grid (`#rooms`), the runs under Runs with "One Alto", as the iOS app's sections; with no room it
shows neither title. Each room card has its
name linked to `room.html?room=rooms/<file>`, its description and its details: its number of Altos and the label of
each, in the room's order. Its thumbnail is the room's `screenshot`, a path in `restricted/` as a run's (for example
`screenshots/network-maze-war.png`), or, when the room says none, the screenshot of its first Alto, as on iOS
(`Room::screenshot`), when `screenshots.json` lists it as saved, and "No screenshot" otherwise, as a run's.
A room whose file is wrong is left out and its
problem shown under the grid, as a run's.

```
http://127.0.0.1:8000/room.html?room=rooms/music-xmsmall.json
http://127.0.0.1:8000/room.html?room=rooms/network-chat.json
http://127.0.0.1:8000/room.html?room=rooms/network-mail.json
http://127.0.0.1:8000/room.html?room=rooms/network-maze-war.json
http://127.0.0.1:8000/room.html?room=rooms/network-names.json
http://127.0.0.1:8000/room.html?room=rooms/network-print.json
http://127.0.0.1:8000/room.html?room=rooms/network-smalltalk-ftp.json
http://127.0.0.1:8000/room.html?room=rooms/network-teleswat.json
http://127.0.0.1:8000/room.html?room=rooms/network-trek.json
http://127.0.0.1:8000/room.html?room=rooms/smalltalks.json
http://127.0.0.1:8000/room.html?room=rooms/time-server.json
http://127.0.0.1:8000/room.html?room=rooms/two-stations.json
```

`two-stations.json` puts two Alto IIs on the diagnostics disk (the run `diag`) on the room's Ethernet cable, as
stations 101 and 102: type `Ftp` on both, then on station 101, at FTP User's `*`, `102#` and RETURN (FTP answers
`< Alto Pup Ftp Server`), `Retrieve DIAG.CM` and RETURN again to confirm the local name; station 102 sends it and
both FTP windows count its 2659 bytes. `time-server.json` puts the Mesa Alto Gateway (the run `gateway`), host 1 of net
1, and the diagnostics disk, station 101, on the cable: with the Gateway in operation on a date `SetTime/mz` gave it,
and `UseCurrent!` clicked in its TimeServer window (YELLOW on the gray background, menu Inactive), `SetTime` on station
101 gets the date over the cable and its header's `Alto 0#101#` becomes `Alto 1#101#`. `network-maze-war.json` puts two
Alto IIs on the games disk (the run `allgames`) on the cable, as stations 101 and 102, for a game of Maze War, with its
steps in its help. `network-chat.json` puts two Alto IIs on the non-programmers' disk (the run `nonprog`) on the
cable, for a conversation with Chat, `Chat/S/E` on station 102 and `Chat/E/N 102'#` on station 101 (the `'` quotes the
`#`, a wildcard of the Executive). `network-trek.json` puts two Alto IIs on the games disk on the cable, for a game of
Trek 2.1, `Trek/B` on station 101 and `Trek/KB` on station 102 (`B` starts a ship in the stellar system Sol, `K` makes
it a Klingon). `network-teleswat.json` puts two Alto IIs on the non-programmers' disk on the cable, for Swat on station
101 to debug station 102, whose Swat ESC ESC Ctrl-Y makes a TeleSwat server; its help has the steps.
`network-smalltalk-ftp.json` puts Smalltalk-76 (the run `xmst76`), station 101, and an FTP server on the run `st76`'s
pack, station 102, on the cable: Smalltalk's `FtpDirectory` leaves for `Ftp`, which fetches elf.pic, and comes back to
show it.
`network-print.json` puts the diagnostics disk, station 101, and the print server of the run `spruce-print`,
station 102, on the cable: `Empress` sends it a memo, and its Dover's 2 sheets show in the card of station 102.
`network-names.json` puts the Gateway and two Alto IIs on the diagnostics disk, stations 101 and 102, on the cable: with
the Gateway in operation and `Ftp` on both, `Adele` and RETURN at 101's FTP User opens the connection that `102#` opens,
as the Gateway looks the name up in the `Pup-Network.directory` of its pack.
`network-mail.json` puts the Gateway, the IFS file server Ivy (the run `ivy`), host 3, and two Alto IIs on the
non-programmers' disk, Alan's and Adele's, on the cable: Alan writes to Adele with Laurel, Ivy keeps the message and
Adele reads it. Laurel 6 speaks to Ivy's own mail server (MTP), not to Grapevine, because the Gateway's directory gives
the registry `PA` one address, Ivy's mail socket; its help has the steps, and each Alto's commands type them.
`music-xmsmall.json` puts the Smalltalk-72 Music System on an Alto I beside
Smalltalk-76 on an Alto II XM;
`smalltalks.json` puts Smalltalk-72's Animation System (`animation`) on an Alto I, Smalltalk-76 (`xmsmall`) on an
Alto II XM and Smalltalk-80 (`st80-maststlk`) on an Alto II XM with the 3K control RAM. Each Alto boots its run's
pack and waits for the commands of its run's help, typed on it once it is focused.

`Pup-Network.directory` is what Xerox's `BuildUnivDirectory.run` of 11-Mar-81 (`_cd8_/pup`) compiles, on an Alto, from
`tools/gateway-pack/Pup-Network.txt`, a line for each machine: its name and its address, `Alan = 1#101#`. To compile it
again after changing a name, put both files on a copy of `os20.16.empty.dsk`, on the cable of a Gateway in operation
that already has a directory: the compiler asks the net for the current version, gives the file the next one, and
without an answer writes nothing.

`./build-ivy-pack.sh` builds `ivy.dsk300`, Ivy's Trident T-300, which no archive has: two scripts in `tools/ivy-pack/`
type at emulated Altos with no screen what an operator of 1984 typed. TFU certifies a blank pack and IFS makes its file
system on it; then, from another Alto's Chat, the user System enrols Alan and Adele and starts the mail, name and time
servers. Run it once, after `./fetch-resources.sh`; it takes from 10 to 20 minutes.

A run file is a room of one Alto too: `room.html` starts it focused and with the keyboard, under the run's name, with
no Overview button, its commands offered from the start and its description and help in the panel. What is wrong with it is
said in the words of `RunJSON` (`the run runs/x.json has no drive0: ...`). The launcher still opens the runs in
`alto.html`:

```
http://127.0.0.1:8000/room.html?room=runs/xmsmall.json
```

From scratch, `room.html` fetches the room, the PROMs of every kind of Alto in it and their packs, and
starts every Alto, each on its own canvas in `#roomScreens`, placed by `RoomStage` (`cpp/InterimHost`):

- A room of two or more starts in the overview (`OverviewArrangement`): every Alto the same size, as large as they all can, with even black gaps, none focused, so no Alto
  gets the keyboard, the mouse or the speaker.
- A key or a button let go out of the page sends it no event, so the page releases all those held on the focused Alto
  when its window loses the focus, and Shift and Ctrl when a key or mouse event says they are up (`modifiersSeen`), as
  after a screenshot's Cmd+Shift+4 that keeps the focus.
- A click on an Alto focuses it (`FocusArrangement`): as large as it can, the others live below it or on its right; a click on another
  moves the focus there; a click on the focused screen locks the pointer on it, as `alto.html`'s does. A click that
  focuses only focuses: its press, its release and its click reach no Alto and lock no pointer, even when the focused
  screen grows under the mouse.
- The Overview button in the masthead (`#roomOverview`, disabled in the overview and hidden in a room of one Alto) goes back to the overview.
- A pinch, with two fingers on a touch screen or on a trackpad, goes one stop, and does not zoom the page: from the overview,
  spreading over an Alto shows it at whole device pixels, then filling the free space, then alone; pinching together goes back. A
  stop that looks the same as the one it leaves is skipped.
- Each Alto has a title (`html/alto-title.js`), the `label` the room file gives it, blue when it is focused and gray otherwise, as short as its text: above its screen or turned on
  its left, whichever leaves the screens larger. Its name opens and closes the Alto's card; its icon shows the Alto alone, filling the window
  over the masthead and the panel (not the browser's full screen, which Esc leaves and Bravo needs), and brings the room back.
- The card of an Alto (`html/alto-card.js`), translucent, over its screen's corner, one open at a time, shows its machine, speed, red below real time, description,
  the activity of its hardware (`html/alto-activity.js`, see "Hardware activity"), a button for each of its commands, the sheets of its Dover (`html/alto-printer.js`), its drives (`html/alto-drives.js`) and its help, the last two folded. It opens for any Alto without moving the focus. A command, enabled once every Worker has
  started, closes the card, focuses its Alto, types the command on it only, through its Worker, as a paste, and gives
  `#roomScreens` the keyboard. The keys, clicks and moves on titles and cards do not reach the Alto.
- Drives, in the card, shows the pack of each Diablo drive. Download pack asks its Worker for the pack as the Alto has it now, with what it wrote
  (`lanePackImage`). From my computer… puts a `.dsk` of the computer in the drive and starts the Alto's lane again in a new Worker: that Alto,
  and those on its cable. The other Altos go on. The page's address does not keep that pack.
- Screenshot, in the card, saves the Alto's screen as a PNG named after its run (`<run>.png`, `<room>-<n>.png` in a room).
- Open a room or run from my computer…, in Info, starts a JSON of the computer, room or run, with its packs from the server. The page keeps its text in
  the tab's `sessionStorage` and loads itself again as `room.html?opened=<file>`, so a reload keeps it; another tab says to open it again.
- The status says why a room is not started ("Not started: ...") and which Altos have no pack in drive 0, so nothing boots on them.
- On a phone every control of the page and the card is at least 44 px tall, and the masthead is one line with the name of the room.
- The Altos move to their new places in 0.3 s when the focus or the stop changes, at once when the window changes its size or the browser asks for reduced motion.
- Each Alto's halt stops only that Alto, and the page keeps the halts in `window.interimHalts`.
- The panel at the right (`#roomPanel`) has two parts that fold, each with its own scroll: Info, the room's name,
  description and background credit, and Help (`html/help-panel.js`), the text of `help/rooms/<file>.html`, or of
  `help/runs/<file>.html` for a run. Each step names the Alto it is for, and its buttons, enabled once every Worker has
  started, focus that Alto, type the command on it and give it the keyboard. A room or run without a text there shows the
  `help` of its JSON. In a window at least 1100 pixels wide and wider than tall the panel stays open beside the room; in a
  smaller one it is closed, and the button Help opens it over the room, translucent.
- The focused screen has no border; every other screen has a thin gray one.
- The page shows behind the Altos the room's `backgroundColor`, `backgroundImage` and `backgroundFit`, keys a room file
  says as a run file does (`html/background.js`, which `alto.html` uses too), and its `backgroundCredit` in the bar under
  the masthead. The launcher paints the room's card with its `backgroundColor`. What the runs say of a background does
  not show in a room.
- A screen with room for less than a tenth above whole device pixels for each Alto point shows them pixel for pixel; any other fills its room.

The PROMs of every kind of Alto go in one folder, `/proms`: the names of the Alto I's (`AltoI/NN_23.BIN`,
`AltoI/C0_23.BIN`...) and the Alto II's do not collide and the dispatch PROMs are shared, so no kind needs a folder of
its own. Each pack goes at its run's path in MEMFS (`/` + the path relative to `restricted/`), so the paths of every
run of the room resolve unchanged.

The Altos of a room run in Web Workers, one for each lane of the room (`Room::lanes()`, `cpp/InterimShared`): an Alto
with no cable, every machine of today's rooms, has a lane, and so a Worker, of its own, with its own pacer, so each
Alto runs at real time as long as the device has a core for it; the Altos on the room's cable, when a room says a
`hostAddress`, share one lane, and one Worker runs them as one `CableLane` (`cpp/InterimHost`, chosen by
`LaneTurns`): plugged into the room's `EthernetHub`, in turns of one microcycle, with one pacer, so both run at one
speed: 0.67× real time each for `two-stations.json` in headless Chrome on 4 cores (0.75× in turns of a frame, with
no cable, before). Measured in
headless Chrome on 4 cores, over the first 60 s: `music-xmsmall.json` 1.00× for both Altos (0.93× on the page's one
thread before), `smalltalks.json` 1.00× for each of the three (0.67× before). A room of more Altos than the device
has cores falls below real time again, each Alto on its own, and its card shows it in red.

- The page (`main.cpp`'s `startRoom`, a `RoomPage_Emscripten`) keeps the `RoomStage`, the room's `lanes()` and the
  speaker; it runs no Alto. For each lane it starts a `room-worker.js` and posts it the room, the lane's
  index, the focused Alto, the PROMs and the packs, copied into the Worker's own MEMFS.
- Each Worker loads its own `InterimAppEmscripten.js` and wasm instance (the same files, cached) and starts its lane
  (`startLane`, a `LaneWorker_Emscripten`): an `InterimMachine_Emscripten` for each machine of the lane, stepped
  through `MachineTurns` from the Worker's own main loop (`requestAnimationFrame` where the Worker has it, else
  Emscripten's timer).
- Frames (`PostedDisplay_Emscripten`, the `MachineDisplays` of the Worker): at the end of a frame the machine paints
  its screen as RGBA into an `ArrayBuffer` and posts it to the page as a transferable, so no copy crosses threads; the
  page puts it on the machine's canvas and posts the buffer back. Each machine has two buffers: when neither is back,
  the Worker skips painting that frame, so frames go no faster than the page draws them, at the display's rate. No
  `SharedArrayBuffer`, so the page needs no COOP/COEP headers.
- Input: the page listens on `#roomScreens` as `InputDevices_Emscripten` does on `alto.html`, takes (prevents the
  browser's default of) what an Alto takes (`takesKey`, `takesMouseButton`, never the paste shortcut,
  `isPasteShortcut`) and posts each key, button, move and paste to the Worker of the focused Alto, whose
  `BrowserInput` gives it to that Alto through the Worker's `RoomFocus`. A click that focuses posts the focus to
  every Worker (`MachineFocus`: the page's `RoomStage` tells `Module.onRoomFocus`); the Worker of the Alto that loses
  it releases what the host held down on it.
- Sound: only the focused Alto is heard. The Worker's `RoomFocus` connects an `AudioSampleBatch` to its focused Alto
  only; at the end of each frame the Worker posts the batch (cycles and words) to the page, which writes it into its
  own `ResamplingAudioSink` (`playRoomSound`) and counts the samples of each Alto in `window.interimSoundSamples`.
- Speed, activity, halts and printed pages: each machine calls `Module.onAltoSpeed`, `onAltoActivity`,
  `onAltoHalted` and `onAltoPagePrinted` in its Worker, as on the page; `room-worker.js` posts them, and the page calls
  its own with the same arguments. The Worker posts each machine's cycles every frame (`Module.roomCycles` on the
  page).

`alto.html` also runs a run as a room of one Alto, but on the page's thread, by `Interim_Emscripten`, whose
`MachineTurns` steps its one Alto from the browser's main loop. In headless Chrome on 4 cores, `xmsmall.json` runs at
1.00× on both pages and its renderer holds about 100 MB on both.

### Open run…, From my computer… and resets

Open run… opens a file chooser for a run `.json` from the computer and boots it; its packs still come from the server.
Each drive shows its pack and has From my computer…, which opens a file chooser for a `.dsk` and boots it in that
drive. Neither can go in the URL, and the status says so. Each boots by resetting the Alto: the page deletes the
running `Interim_Emscripten` (its main loop, `AudioContext` and listeners stop) and starts a new one with the run's
control RAM, the PROMs and both drives' packs, as they were fetched, so what the Alto wrote on them is lost. The
buttons cannot be used until the runtime is ready.

### Download pack

Each drive has a Download pack button, enabled while an Alto runs with a pack in that drive. It downloads the pack as
the Alto has it then, what it wrote included, named as the pack (`xmsmall.dsk`, or the name of the file from the
computer): `DiskPackFile` keeps the Alto's writes in its copy of the image, never in its file, so `packImage(unit)`
(embind) asks it for that copy, `bytes()`, already in the `.dsk` format, and the page saves it with a `Blob` and an
`<a download>`. Nothing is kept in the browser: a reset or a reload goes back to the served or chosen pack, and the
downloaded one boots again through From my computer…. While the canvas holds the pointer, Esc frees it to reach the
button.

### Screenshot

The Screenshot button, enabled while an Alto runs, downloads the Alto screen (the canvas, 606x808) as a PNG named
after the run file (`st80-maststlk.png`, `alto.png` with no run). Like Download pack it is outside the canvas: Esc
frees the pointer to reach it. To add a run's screenshot, press Screenshot when the screen shows what you want and save
the PNG as `resources/restricted/screenshots/<run>.png`, then restart `./serve-wasm.sh` (it lists the saved
screenshots) and reload; no build needed.

### Printer

A run with `"printer": "dover"` (`spruce-print.json`, `orbittest.json`) gets the Orbit board and a Dover, and the
page shows the Printer panel. `Interim_Emscripten` keeps the sheets in a `PrintTray` (`cpp/InterimHost`) and hands the
page each one as a PNG (`PrintedPagePNG`, `cpp/InterimPlatform/printing`) through `Module.onAltoPagePrinted(machine,
pages, png)`, `machine` the index of the Alto in its room, 0 for the run's: the panel adds a thumbnail, stood up as
the sheet comes out of the Dover, with Download PNG (`<run>-page-<n>.png`). Download PDF writes every sheet the run's
Alto printed so far (`Module.printedPagesPDF`, `PrintedPagesPDF`) as `<run>.pdf`. A room shows the same in the card of the Alto, named after
its run (`<room>-<n>-page-<p>.png`, `<room>-<n>.pdf`, the PDF asked to its Worker, `lanePrintedPagesPDF`), and its status says whose card has the new sheet. A run with another printer is
refused, as `RunJSON` refuses it. `test/browser/printer-test.cpp` and the app checks of `interim-browser-tests` test it with a
page made by the test, not a Xerox sheet.

## Hardware activity

`alto.html`, under the speed line, and `room.html`, in the card of each Alto, show, once a frame, what the hardware did in that frame. It answers "is it running or
hung?" when the screen shows nothing new. Its lights are an emulator aid: a real Alto has no such lamps.

- **Counting in the core, by Decorators** (`cpp/Interim/activity/`): `CountingTaskSpecificFunctions`,
  `CountingDiskPack` and `CountingAudioSink` implement every method of their interface, pass each call through, and
  count into plain values (`TaskActivity`, `DiskActivity`, `AudioActivity`). No Observer interface, and no call into
  JavaScript per event.
- **Wiring, in the host** (`AltoHardwareActivity`): it connects a `CountingTaskSpecificFunctions` in place of every task's
  functions but the emulator's (`AltoHardware::taskSpecificFunctions` answers the connected ones, `AltoHardware::connect` puts the counter in their place), and answers a
  counter for each pack and audio sink (`counting`, `countingTrident`), which `InterimSession` loads into and connects to its `Alto`. The emulator's functions are built inside `Processor`, so the
  emulator's cycles are the frame's cycles minus the other tasks' counted ones; Processor calls `executing()` once a
  cycle for the executing task, so that is exact (the core acceptance test `AltoIIActivityTest` counts all 16 and gets
  every cycle once). After each frame `InterimSession` shows the activity to `Interim_Emscripten`, which hands
  `ActivityJSON` to `Module.onAltoActivity` (one call a frame), and calls `startFrame()`, the one modifier: every other method is a query.
- **What it shows:**
  - Running / Halted (`Alto::isHalted`).
  - A bar of the frame's cycles by group (emulator, disk = KSEC + KWD + TRIDENT OUT + TRIDENT IN, Ethernet, memory
    refresh = MRT, display = DWT + DHT + DVT + CURT, other) and each task's cycles by its microcode name
    (`MicrocodeNames::task`), the manual's title on hover. The Trident tasks 3 and 17B appear on a run with the Trident
    board, the Orbit task 1 (in the other group) on a run that prints on the Dover; an unused task appears only when it ran.
  - The emulator's MPC (`Processor::mpc`) and the Nova PC, R6 (`$PC $R6` in AltoCode24.mu; ContrAlto 2's debugger reads
    `R[6]`), in octal; "moving" lights when the PC changed during the frame. Microcode loaded in the control RAM may use
    R6 for something else.
  - DP0 and DP1: read, write and seek lights for the frame, and the cylinder, head and sector of the last word, or
    "no pack". The drive reads every sector that passes under its heads from the pack, so the read light needs the disk
    word task (KWD) to have run too; KWD runs only while the controller transfers words (0 cycles a frame at the idle
    Executive). Write: the drive wrote back a sector. Seek: the heads changed cylinder (a seek reads the sector under
    them at every cylinder it steps through).
  - Trident 0 to 7, one row for each Trident drive that holds a pack (`AltoHardwareActivity::tridentLights`, packs
    counted by `CountingDiskPack`, as the Diablo packs): read and write lights for the frame. The Trident controller
    reads its pack only while it transfers, so read needs no task's cycles. There are no cylinder, head or sector
    lights for Trident drives.
  - The DAC's samples per frame.
- **One source:** `ActivityJSON` gives each task its group (`TaskGroup`) and each drive the place of its heads as text
  (`HeadsPlace`), which the pages show as they come. The iOS app's `ActivityText` takes the place from `HeadsPlace` too.
- **In the card of an Alto** (`html/alto-activity.js`): Running / Halted, the bar, the lights and cylinder of DP0 and DP1,
  a row for each Trident drive of its run and the Ethernet task's cycles; "Details", folded, has each task's cycles, the
  MPC, the Nova PC, the head and sector of each drive and the DAC. Every Alto of a room shows its own, focused or not. A closed card draws nothing; one
  that opens draws the last frame, so an Alto that halted says Halted.

## Sound

The core's `AudioDAC` hands every word the Alto stores at 177776B to an `AudioSink` (Observer) with the cycle of the
store (`writeSample(cycle, sample)`), read from the `CycleClock` of its `AltoHardware` (`AltoHardware::clock()`, the Scheduler's
cycles, 170.068 ns each). The page plays each sample at the time the Alto wrote it, as the hardware does, instead of
assuming a steady 13 kHz as ContrAlto 2's `SDLAudioSink` does. ST-72 Music's FM microcode (music.dsk on the Alto I),
for instance, stores a sample every 449 cycles on average (13.1 kHz, not 13), from 350 to 8064 cycles apart; played at
13 kHz it would sound 13 cents flat and drift 77 ms every 10 s. `InterimSession` connects
the Alto's DAC to an `AudioOutput_Emscripten` through the counter of its `AltoHardwareActivity` and with the Alto's clock; it plays through Web Audio:

- `ResamplingAudioSink` (Adapter: `AudioSink` -> levels for the audio device) queues `StampedSample`s (cycle and word)
  in an `AudioSampleQueue`. Unsigned 16-bit mono, 100000B is silence, as ContrAlto 2. `nextLevel()` gives one frame
  of the device, a float in [-1, 1): the newest sample stored by the frame's cycle, held until a later frame reaches
  the next sample's cycle. A sample-and-hold in time, as the DAC holds its word until the next store: samples stored
  between two frames are skipped, silence before the first sample, the last sample while the Alto stores no more.
- `PlaybackClock` gives the Alto cycle of each device frame: it counts in nanoseconds times the device's rate, so a
  frame adds exactly 10^9 and a cycle is 170 times the rate (`AltoTiming::CYCLE_NANOSECONDS`, no copy of the Alto's
  5.88 MHz). It never drifts: 17 s at 48 kHz are exactly 100,000,000 cycles.
- Playback trails the emulated time, a jitter buffer: the emulator runs in bursts, one per animation frame (up to
  `RealTimePacer::MAX_FRAME_MILLIS`), and the device pulls blocks of 2048 frames (about 43 ms). A sample stored in a
  cycle playback has already passed (the emulator fell behind real time, or the tab slept) moves playback back to
  0.1 s (`LATENCY_CYCLES`) before it, and a sample queued for a later cycle than a new one's is dropped: it is of the
  Alto the room focused before, whose cycles ran ahead. A sample more than 0.25 s ahead of playback (`MAX_LEAD_CYCLES`: the first sample
  of a program that starts long after the page, or the Alto running while the `AudioContext` waits for a gesture)
  moves playback forward to 0.1 s before it; the samples it skips are dropped, the newest of them held. So the sound
  trails the Alto by 0.1 to 0.25 s, plus the node's block.
- The queue holds 32768 samples, the 0.25 s playback may trail at one store every 45 cycles (131 kHz; the Nova
  sawtooth stores one every 80 cycles). When it is full, the oldest sample is dropped, so memory stays bounded.
- `AudioOutput_Emscripten` opens an `AudioContext` at the device's rate and a `ScriptProcessorNode` of 2048 frames,
  one channel, connected to its destination; its `onaudioprocess` (`EM_JS`) asks the wasm for each block
  (`render(frames)`) and copies it from `HEAPF32`. Browsers start an `AudioContext` only after a user gesture: the
  page starts the Alto by itself, so a `pointerdown` or `keydown` anywhere in the page resumes it.
- The node runs on the main thread, with the emulator, between its frames: no shared memory, no locks, no
  cross-origin isolation headers. A room's Altos run in Web Workers (see "Rooms"): the Worker of the focused Alto
  posts its samples to the page, which writes them into its own `ResamplingAudioSink` on the main thread. An `AudioWorklet` would run on the audio thread and need a `SharedArrayBuffer` ring
  (COOP/COEP headers) or messages; `ScriptProcessorNode` is deprecated but every browser still plays it.

Why the queue and the resampling are in the host, not in the core (`cpp/Interim/audio`): the core emulates the Alto
and stamps each sample with its cycle; a device rate and a jitter buffer exist only on the host. `AudioSampleQueue`,
`StampedSample`, `PlaybackClock` and `ResamplingAudioSink` are plain C++ (no Emscripten API), tested natively and in
Chrome, so they are in `cpp/InterimHost`, the host code every host shares.
