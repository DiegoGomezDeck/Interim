# Interim for the browser (Emscripten)

The Interim core (`cpp/Interim`) and its file Adapters (`cpp/InterimPlatform`) compiled to WebAssembly with a host
that draws the Alto screen on a plain HTML `<canvas>` and feeds the browser's keyboard and mouse to the core's
`InputDevices`. No SDL, no WebGL.
This folder is outside `cpp/`, so Babel never converts it.

## Layout (after g3m's `Emscripten/`)

- `../cpp/InterimShared/`: the runs every host and the Java SDK share (`Run`, `RunJSON`, `RunCatalogue`,
  `RunText`), tested natively by `cpp/InterimTests` (`src/shared/`) and in Chrome by this folder's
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
    Strategy `OneKRAMConfiguration` or `ThreeKRAMConfiguration`) that the session of an `InterimMachine_Emscripten` builds its `Alto` with;
    any other size is refused with the sizes it knows.
- `InterimEmscripten/InterimEmscripten/`: the browser host. Files named `*_Emscripten.cpp` use Emscripten's APIs; the
  rest is plain C++ in the browser's own terms, tested natively and in Chrome (`test/unit/`).
  - `KeyboardEventCodes`: the key of the HID table (`HIDKeyCodes` of `cpp/InterimHost`, the one of the iOS app) that each browser code is, and
    through it its `AltoKey` or `KeysetKey`. The browser's mouse buttons go to `MouseButton`
    through `MouseEventButtons`, in `cpp/InterimHost`.
  - `PasteShortcut`: whether a keydown is the paste shortcut, Cmd+V on an Apple platform (`navigator.platform`),
    Ctrl+V elsewhere, by the V the key types in the user's layout.
  - `BrowserInput`: a browser's keyboard and mouse events, by their `code`, `key` and `button`, on the Alto a
    `RoomFocus` focuses: the Alto key or keyset key of a code (`KeyboardEventCodes`), the Alto mouse button of a
    button (`MouseEventButtons`), a move, a pasted text; each event answers whether it took it, and `isPaste` tells
    the platform's paste shortcut (`PasteShortcut`), which it leaves to the browser. `room-worker.js`
    hands it the events the page posts.
  - `MonospaceConsoleText`: a text as one `console.log` format, `%c` and its `%` signs doubled, with the monospace style
    that keeps its columns.
  - `LogSink_Emscripten`: the `LogSink` (`cpp/InterimHost/log`) that writes each line with `console.log`.
  - `PageLog_Emscripten`: embind's `PageLog`, the log of a page: its version, the room that starts and from where, or why it
    does not, and what the Workers of its lanes tell the page: each Alto ready, its speed, of which it logs only that the
    room turns slow or is back to real time, a halt; and the snapshots saved, not saved and refused.
  - `FetchedRunFolder`: the `RunFolder` of the run files the lobby fetched, each named with its folder
    (`runs/games.json`), so a `RunCatalogue` reads them and says what is wrong with one as `room.html` does.
  - `LauncherRuns_Emscripten`: embind's `LauncherRuns`, the runs of the lobby: a `RunCatalogue` of a
    `FetchedRunFolder` without the runs on the UDP cable, which the web cannot run; `runs()` as
    the pages' objects, each with its icons, Ready to use if the server has one of its snapshots, and `problems()`.
  - `LobbySelection_Emscripten`: embind's `LobbySelection`, which cards the lobby shows (`LobbySelection` of `cpp/InterimHost`), the
    rooms numbered first and then the runs: `filters()`, `filter()`, `choose(name)`, `search(text)`, `text()`, `shows(card)` and `commandFoundIn(card)`.
  - `LauncherRooms_Emscripten`: embind's `LauncherRooms`, the rooms of the lobby: a `RoomCatalogue`
    (`cpp/InterimHost`) of the fetched room files; `rooms()` as the lobby's objects (file,
    name, description, how many Altos it has and the screenshot of the
    room) and `problems()`.
  - `Credits_Emscripten`: embind's `credits`, the `introduction` and the `list` of `Credits` (`cpp/InterimHost`) as the
    lobby's objects (name, contribution and link).
  - `Origins_Emscripten`: embind's `origins`, the `introduction` and the `list` of `Origins` (`cpp/InterimHost`) as objects (name, site,
    account and link), and the list of those of a room, the `origins` of its plan. `html/origins-list.js` shows a list of them on either page.
  - `HelpText_Emscripten`: embind's `helpSections` and `helpHTML`, a text of `resources/help/` with its shared sections and the labels of the room's Altos as the HTML of the panel (`HelpText` of InterimHost)
  - `MarkedTextElement_Emscripten`: embind's `showMarkedText`, a run's description, help or command in an element of
    either page, as `MarkedText` (`cpp/InterimHost`) splits it: its commands, between backticks, in `<code>`, the rest
    as text nodes, never HTML.
  - `RunObject_Emscripten`: a `Run` as the JavaScript object the pages show (its fields with the defaults `RunJSON`
    gives, its `model` (`InfoText`), each command's `label`, `text` and `typed()`, and each Trident pack's `name` and whether it is `blank`, one
    `BlankTridentPack` names, which is not fetched), or the `problem`
    that keeps the web from running it: a run on the UDP cable, as a browser has no UDP.
  - `AudioOutput_Emscripten` (the page's speaker), `InterimMachine_Emscripten` (one Alto
    of a room, in its Web Worker: its PROMs, read from the PROM folder or from that of the `roms` of its `Run`, the `RunSession` of `cpp/InterimPlatform` that runs its `Run` with
    the packs at the run's paths, and the `InterimSessionHost` Adapter of it, as `Interim_iOS`'s machines are; it knows
    its index in the room and passes it first to `Module.onAltoSpeed`, `onAltoSpeedBars`, `onAltoActivity`, `onAltoPagePrinted` and
    `onAltoHalted`, and its halt stops only it; a `FocusableMachine`), and its `PostedDisplay_Emscripten`, which posts each
    frame to the page.
  - `RoomPage_Emscripten` (`room.html`'s room: its `RoomStage`, the pinches of its touch screen and trackpad, its lanes, the page's speaker, a `MachineFocus` that
    tells the page which Alto is focused) and `LaneWorker_Emscripten` (the Facade of one lane of a room in a Web
    Worker: its machines, a `RoomFocus` over them whose speaker is an `AudioSampleBatch`, their `BrowserInput`, their
    `LaneTurns` stepped from the Worker's main loop, and the cycles and sound it posts to the page each frame); see
    "Rooms".
- `InterimAppEmscripten/`: `main.cpp` (embind, for `room.html`, `readRoom`, a room or run file read by `RoomJSON`
  as its name, description, help, runs (each the object `RunObject_Emscripten` makes of the `Run`, so no page keeps a copy of the run format), labels and snapshots, or its `problem`, `startRoom`, which makes its `RoomPage_Emscripten`,
  `resizeRoom` (the place of `#roomScreens` and the window in window coordinates, and the device pixel ratio), `showRoomTitleBars` (whether the title bars show and take space), `showRoomPanelButton` (whether the button of the panel does), `wireRoom` (the cable and the devices of the room with the packs its drives have now), `isRoomWired` (whether the room has a cable or a device to draw), `isRoomWiringShown` (whether the overview draws them, which goes by its space until someone chooses), `showRoomWiring` (the choice), `roomButton` and `isStill` (the texts and the times of the room button, and how far a finger held still may move), `roomPlacement` (where the button of the panel goes, which Alto is
  focused, whether it is alone, and for each Alto whether it shows, where its screen and title go and whether its title is turned), `roomCard` (where a card of a size goes for an Alto),
  `roomLanes`, `readSnapshot` (why a snapshot does not open in the room, or nothing, the screen of each of its Altos as RGBA bytes, its notes, and the JSON of the room it opens in, its own or the page's), `roomCarriedBy` (the file name and the JSON of the room a snapshot carries, and its notes, or the `problem` that keeps it from opening), `wholeSnapshot` (the bytes of a snapshot with its disks back in it, or the `problem`), `snapshotToSave` (the bytes of a snapshot of the lanes given, with or without its disks and its ROMs, or the `problem`), `tapRoom`, `focusRoom`, `enlargeInTheRoom`, `reduceInTheRoom`, `beginRoomPinch`, `pinchRoom` and `turnRoomWheel` (they answer whether the pinch changed the view), `showRoomOverview`, `roomFocused`, `playAltoSound`, `playAltoNoises`, `isHardwareSoundOn`, `switchHardwareSoundTo`, `areFansAndMotorsOn`, `switchFansAndMotorsTo`, `takesKey`, `takesMouseButton` and `isPasteShortcut`; for `room-worker.js`
  `startLane` and `startLaneFromSnapshot`, which start one lane of the room in a Web Worker (`LaneWorker_Emscripten`), and `laneFocus`,
  `laneKeyDown`, `laneKeyUp`, `laneMouseDown`, `laneMouseUp`, `laneMouseMoved`, `laneTouchBegan`, `laneTouchMoved`, `laneTouchEnded`, `laneTouchCancelled`, `lanePaste`, `lanePowerOff`, `lanePowerOn`, `lanePause`, `laneResume` and `laneSnapshot`; `systemPROMs`; and `taskGroups`, the names of `TaskGroup::all`, which `alto-activity.js` draws a bar for; logs the `AltoBanner` as one monospace message
  to the console, on a page, not in a Worker), `html/index.html` (the lobby, the root of the site, which loads the same wasm to read the runs),
  `html/room.html` (the page that runs the Altos of a room or a run; each canvas shows `html/splash.png`, the launch splash of iOS at 2x, scaled smoothly,
  while the page fetches and until its first `Module.onAltoActivity`, the first frame, and keeps it when the Alto cannot start; the page around them is
  plain gray, or the background of the room or run, so no dither blurs the edges of the Alto screen), `html/alto.html` (the address of a run before it opened in `room.html`: it goes there, so a saved link works), `html/interim.css` (the dark look both pages share, the lobby on
  `--beige`, the color of the Alto's plastic; `--desktop` is the 50% black and white dither of the Smalltalk desktop, which a room offers as its background: a 2 by 2 PNG drawn pixelated
  with one CSS pixel per check, the size of an Alto pixel on the canvas: one device pixel at 1x, 2 by 2 at 2x, and still black and white at 1.25x, where
  checks of 1 and 2 device pixels alternate (a CSS gradient turns gray there); texts outside a panel sit on a `.caption`; a `<code>` too long for its line, as a long command, wraps, anywhere if it must,
  so no text scrolls the page sideways), `html/pressed-buttons.js` (every page and every help loads it: a button, a card of the lobby or the title of a part that folds has the class `pressed` while
  it is held, and for at least 200 ms, so that a quick tap can be seen, also in a video of the screen; a finger that scrolls presses nothing, a button worked with the keyboard or by a script looks pressed too, and
  the action of the button never waits),
  `html/page-log.js` (the lobby and the rooms start their `PageLog` with it, and with the version in `help/shared/version.html`. To read the log, open the
  browser's console and filter by `Interim:`), `html/favicon.ico` and
  `html/icons/` (the Interim icons both pages link: PNGs of 16, 32, 48, 192 and 512 pixels and the 180 pixel
  apple-touch-icon), `html/room.html` (the page of a room) and `html/room-worker.js` (the Web Worker of each lane of a room, see "Rooms"); the build copies
  `resources/runs/` (the run files), `resources/rooms/` (the room files) and `resources/help/` (their helps, as `help/`, and the pictures of the Encyclopedia, as `encyclopedia/pictures/`), which every host reads, next to the page, and writes
  `runs/index.json` and `rooms/index.json` with `tools/list-runs.sh` (see "Runs").
- `test/unit/`: doctest suite of the plain C++ host, built with the shared host's tests (`cpp/InterimTests/src/host/`). `test/browser/`: test programs (display, audio, printer, alto: a deleted `LaneWorker_Emscripten` requests no more frames, and an `InterimMachine_Emscripten` whose Alto halts tells the page once). `test/runner/` builds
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
  PROMs, Alto II XM or Alto I, or `ROM/ACSOURCE.OLD` (answered 404 by a route), a room whose Altos name `roms` of their own (images of zeros served by routes, with no `restricted/`: each folder fetched once, two of one cable with different ROMs, a missing folder, its snapshots with and without the ROMs), the drives, the buttons disabled until the runtime is ready, the
  lobby, its rooms before its runs, the screenshot of their first Alto and the problem of a wrong room, `room.html` (every Alto of the room started in
  the overview, each in a Web Worker of its own whose frames the page draws, a click focusing an Alto, the arrows of its title making it larger and smaller and the Overview button going back, the one of `runs/xmsmall.json`, which starts focused, with the keyboard and no Overview button, a ? typed on the focused Alto, the panel with the help of a room, of a run and of a room with none, beside the room or over it, and the command of a step typed on its Alto, each Alto's title, the background and the border chosen in the panel, and the card a title opens with its description, speed, hardware activity, drives, printed sheets, screenshot, help and commands, a run and a room opened from the computer, a run in a phone, the command typed on it only, one Alto alone, a stop for each pinch on the trackpad and with two fingers, the Altos moving to their places, or at once with reduced motion, which every other check asks for, the screens at whole device pixels when there is room for less than a tenth above them, the focused music Alto heard and no other, the power button of a room with an Alto of each `power`, the problem of a wrong room, the choice between starting from scratch and a snapshot, and `SetTime` on the `time-server` room opened from its snapshot, when it is there; alone, with the speed checks, each of the three Altos of `smalltalks.json` at real time), its Highlights, its filters and its search, and its Open…, the Download of a pack (see "Download pack"), the screenshots (see "Screenshot"; the lobby's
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

`./run-web.sh` does it all. By steps, from the repository root, with Docker (the emscripten/emsdk:6.0.12 image, and the image of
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
the click's release, even when Option is let go first. Using Interim, a part of the panel of a room, says so.

On a touch screen the Alto screen is a trackpad (`Trackpad`, in `cpp/InterimHost`): a finger dragged anywhere on it
moves the cursor from where it is, as far over the screen as the finger goes, and a tap clicks where the cursor is
(`FingerTap`): RED with one finger, BLUE with two, as the right click of a trackpad, and YELLOW with three. RED does not wait for a second tap,
so two taps are a double click. Two fingers are a pinch, and click nothing, once they come 16 pixels nearer or farther apart.
A tap while its button is held already clicks nothing, so the button stays down until it is let go.
The page neither scrolls nor makes mouse events of those touches, so a tap does not lock the pointer; Using
Interim tells it under With your fingers. In a room only the focused Alto takes the finger, through its Web
Worker: a tap on another Alto focuses it and does not click on it.

A touch screen, `(hover: none) and (pointer: coarse)`, also shows the buttons RED, YELLOW and BLUE
(`html/mouse-buttons.js`), below the Alto screen or, in a window at most 500 px
tall, beside it. Each holds its mouse button from the touch until the last finger on it lifts, so one finger holds a
button while another drags, to select or to choose in a menu: they are the Web Worker's `mouseDown` and
`mouseUp` on the focused Alto.

`BrowserInput` hands every key, mouse button and keyset key event to the core's `InputPacer`, through the
`PacedInput` (in `cpp/Interim`) of the focused Alto, which `Alto::run` elapses by the cycles it runs. When a room's focus moves, the Alto that loses it has every key, mouse button and keyset key the host held down released, paced the same way. The Alto has no input latches: software reads UTILIN (177030B)
and KBDAD (177034B-177037B) when it likes, and the Alto OS keyboard handler takes one key transition per 60 Hz field.
So the `InputPacer` applies one change at a time, each held before the next: a mouse
button twelve fields of 98000 cycles, as SHAZAM reads the buttons up to nine fields apart while its movie runs, a keyset key six, as Smalltalk-76 reads UTILIN up to four fields apart, and a key two fields before another key changes.
The same key changes again only six fields later, and SHIFT, CTRL and LOCK have six before and after them (`KeySettling`): Smalltalk-80 reads the keyboard up to five
fields apart, and Chess, on Mesa, misses a press of two. A change after a longer pause applies at once. Up to 256 changes wait for their turn, a line typed faster than that. A press and release that both come between two frames (a quick click, a synthetic
keydown and keyup in one JavaScript task) reach the Alto. The browser tests type a `?` in the Executive that way.

Cmd+V on a Mac, Ctrl+V elsewhere, types the clipboard's text into the Alto while the canvas has the focus (a click on
it gives it). The shortcut's keydown is left to the browser, neither pressed on the Alto nor prevented, so the browser
fires its `paste` event on the canvas; the page takes the event's `text/plain` (no permission asked)
and `BrowserInput` hands it to the `PacedInput`'s `PastedText`, which types it through the `InputPacer` as each frame elapses: each
character's key down and up, with SHIFT_RIGHT down around it when the character is shifted, at the pace of the `InputPacer`: eight
fields a character, about seven a second, and three times as long for shifted ones. Smalltalk-76 keeps up to 31 key events while it is busy, a press and a
release each, so a text of a hundred letters or more may still lose some there, as on a real Alto. `KeyboardCharacters` gives each character its key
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

They also open `room.html` in WebKit itself, WebKitGTK's MiniBrowser driven by `WebKitWebDriver`, boot `runs/xmsmall.json`
and fail on any error a page throws, when they are installed (on Linux `apt-get install webkit2gtk-driver xvfb`;
`WEBKIT_WEBDRIVER` and `WEBKIT_MINIBROWSER` name others; with no `DISPLAY` they start `Xvfb`); otherwise that check is skipped.

The build copies `resources/roms/`, the ROM images written for Interim, beside `runs/`. The ROMs of Xerox and the disks are never built in: `serve-wasm.sh` links the checkout's `resources/restricted` into the served
build folder as `restricted/`. `tools/serve-page.py` serves that folder with `Cache-Control: no-cache`: the browser asks
before it uses its copy of a file, and gets the file again only if it has changed. It also isolates the page, for the threads of a room's cable (see "Rooms").

## Runs

A run names what the Alto runs. It is a JSON file, which both pages read with the C++ of `cpp/InterimShared`, as the
iOS app does: `room.html` with `RoomJSON`, which reads a run as a room of one Alto, through the wasm's `readRoom`, and the lobby with `RunCatalogue` and
`LobbySelection`, through the wasm's `LauncherRuns` and `LobbySelection`:

```
{"name": "Smalltalk-80", "description": "The Smalltalk that left PARC for the rest of the world: windows, a workspace and a browser", "help": "At the Executive type: `altost80 altost80feb8.im` · Mouse: left RED, middle or Option+click (Alt+click) YELLOW, right BLUE.", "screenshot": "screenshots/smalltalk-80-turtle-spiral.png", "controlRAM": "3K", "drive0": "disks/diablo/good/maststlk.dsk", "drive1": null}
```

- `name`: shown in the header of `room.html` and as the title of its card in the lobby.
- `description`, `help`: optional, one line each: what the run is, and what the user can type at the Executive. Shown
  in the panel of `room.html`, and the description in the run's card in the lobby; nothing is shown when absent. The page
  never types the help: the user does. A command between backticks (`` `resume xmsmall.boot` ``) shows in monospace,
  without them; the rest is plain text, never HTML.
- `screenshot`: optional, a PNG of the run's screen, path relative to `resources/`. The lobby shows it on
  the whole of the run's card, which has the proportion of the Alto screen, 606 by 808, under a dark translucent panel with the name, the
  description and the icons over the bottom, that blurs it softly, without the Alto, control RAM and packs; on a phone, or in a narrow or
  low window, the card is smaller and leaves out the description too. No screenshot when absent, not saved or when it cannot be fetched. The lobby
  asks only for the screenshots listed in the page's `screenshots.json`, which the build writes from
  `resources/screenshots/` (`tools/list-screenshots.sh`, every PNG there, a room's as a run's) as it copies them into the page, so a
  run with no saved screenshot causes no 404. They are in git, but Interim's license does not cover them (`resources/screenshots/README.md`).
  Its name says what the picture shows, in lowercase words joined by dashes, not the name of the run file: `st80-maststlk.json` names
  `screenshots/smalltalk-80-turtle-spiral.png`. Each run has its own.
- `system`: `"Alto II XM"`, the default when absent, or `"Alto I"`, which the Smalltalk-72 Music System needs.
  Explicit, never guessed from the pack. Shown next to the name and in the lobby.
- `controlRAM`: `"1K"`, the Alto II's standard control RAM and the default when absent, or `"3K"`, the 3K RAM option
  Smalltalk-80 needs. Explicit, never guessed from the pack.
- `hostAddress`: optional, the Ethernet host address of the run's Alto, the one wired on its backplane that RSNF reads
  (Hardware Manual 3.4, 7.1), as a string of 1 to 3 octal digits, as the manual writes it: `"123"` is 123B.
  `"42"` (42B, ContrAlto's default) when absent. From `"1"` to `"375"`: 0 is broadcast, 376B diagnostics and 377B
  Ethernet booting, so they are refused, as are numbers, other strings and null, saying
  `the run runs/x.json says hostAddress "0": it is the Alto's Ethernet host address in octal, "1" to "375"`.
  Two Altos on one cable need different addresses.
- `power`: optional, how the run's Alto is powered: `"auto+button"`, the default when absent, starts by itself and has a power
  button in its card; `"auto"` starts by itself and has no button; `"button"` stays off until its button is pressed (see "Power").
- `bootKeys`: optional, the keys held down each time the run's Alto is powered on, until its boot has read them, as `["BS", "QUOTE"]`, which
  brings NetExec over the cable. None when absent or `[]`. A boot reads only the keys of the first two words of the keyboard, 177034B and 177035B, so any other
  name is refused, with the list of those: `the run runs/x.json has the boot key "RETURN": a boot reads only "DIGIT_5", ...` (`BootKeyNames`).
- `ethernet`: optional, the cable the run's Alto's Ethernet is plugged into: `"none"`, the default when absent, or
  `"udp"`, ContrAlto 2's UDP cable (one broadcast datagram per packet on port 42424 of a subnet), which only the
  native `./alto-run.sh` plugs into. A browser has no UDP, so the page refuses a `"udp"` run, saying
  `the run runs/x.json says ethernet "udp": a browser has no UDP, so the web cannot plug its Alto into the UDP cable`,
  and the lobby leaves it out; the iOS app plugs it into its cable of unicast links to the other iOS Interims (iOS/README.md, Ethernet). Any other value is refused: `it is "none" or "udp"`.
- `backgroundColor`: optional, the color of the page around the run's Alto, as `"#24483e"`: a # and six hexadecimal digits,
  red, green and blue. Black when absent. Any other value is a problem, which `room.html` and the iOS app say as for the
  other fields: `the run runs/x.json says backgroundColor "green": it is a color written "#rrggbb", in hexadecimal`.
  The lobby paints the run's card with it, its texts dark on a light color (`BackgroundColor::isLight`); a run in
  black, said or not, keeps the plain card. A room shows its own, not those of its runs.
- `backgroundImage`: optional, an image behind the run's Alto, over its `backgroundColor`, shown as it is: the path of a
  JPEG or PNG in `backgrounds/` (`resources/backgrounds/`, in git, each credited in its README), as
  `"backgrounds/balloons-by-day.png"`, or in `restricted/` (`resources/restricted/`, never in git nor published).
  Any other value is refused. An image that is missing leaves the color. A room shows its own, not those of its runs.
- `backgroundFit`: optional, how the image takes the page: `"fill"`, the default, covers it and may cut the image;
  `"fit"` shows it whole; `"tile"` repeats it at its own size. Any other value is refused.
- `setup`: optional, what the demo proposes in Setup, an object with any of `"titleBars"`, `"cableAndDevices"`,
  `"hardwareSound"`, `"fansAndMotors"` and `"roomButton"`, each true or false, `"altos"`, which is `"screen"`,
  `"keyboard"` or `"whole"`, `"background"`, `"room"` (its own), `"black"`, `"gray"`, `"white"`, `"beige"` or `"dither"`, and
  `"border"`, `"none"`, `"black"` or `"white"`: `"setup": { "hardwareSound": false, "altos": "whole" }`. Names and values that
  Interim does not know are passed over. A snapshot carries the values of whoever saved it in the same key of its room.
- `backgroundCredit`: optional, whose the image is and its licence, a text the side panel shows.
- `snapshots`: optional, read when the file is opened as a room of one Alto: see [Rooms](#rooms).
- `drive0`, `drive1`: the packs of DP0 and DP1, paths relative to `restricted/` (the folder `serve-wasm.sh` links next
  to the page), or `null` for no pack. `drive0` must be there; `drive1` may be left out.
- `trident0` ... `trident7`: optional, the packs of the Trident drives: a `.dsk80` (T-80) or `.dsk300` (T-300) image
  relative to `restricted/`, `"blank T-80"` or `"blank T-300"` for a blank pack made in memory, as ContrAlto 2's New
  Trident, or `null` for an empty drive. A run that names any of them has a Trident board (TriCon) with 8 drives; a
  run that names none has no board, as the standard Alto. `room.html` fetches `<pack>.gz`, the image compressed with
  gzip: `./serve-wasm.sh` compresses it as it sends it, in a second or two, again only when the pack has changed, and
  writes no file for it. `TridentPackFile` reads it with zlib: a T-300 pack travels in 15 MB instead of 289 MB, and holds in memory
  only its headers, labels and the data records that are not all 0 (spruce-server.dsk300: 45 MB). The card of
  the Alto has a row of lights for each drive with a pack. What the Alto writes on a Trident pack
  lasts until the next reset: there is no Download pack for them yet. Any other value is a problem:
  `the run runs/x.json says trident2 true: it names a Trident pack, or null`.
- `roms`: optional, the folder of the Alto's own ROM images, relative to `resources/`: `"roms/sieve"`, for microcode written for Interim, with
  nothing of Xerox. The folder is in `resources/roms/`, in git, and has the images flat, with the names of its `system`: `U55`, `U64`, `U65`, `U63`, `U53`,
  `U60`, `U61`, `U62`, `C0` ... `C3` and `ACSOURCE.OLD` for an Alto II XM. With no `roms`, or null, the images are those of Xerox (see below). Each
  machine of a room says its own. Any other value is a problem:
  `the run runs/x.json says roms "sieve": it is "roms/" and the name of a folder there, of letters, digits, - and _, or null`.
- `featured`: optional, also in a room, `true` for a run the lobby and the iOS app's list show before the user asks for all of them;
  `false` when absent. Any other value is a problem: the lobby and the iOS app leave the run out and say
  `the run runs/x.json says featured "yes": it is true or false`, and `room.html` does not start it, saying the same.
- `backport`: optional, also in a room, for a program written for another machine and changed by us to run on the Alto: `"full"`, or
  `"partial"` when only a part of it was. The card in the lobby and in the iOS app is labelled Backport or Partial backport. It is no topic
  and has no filter. Any other value is a problem: `the run runs/x.json says backport true: it is "full" or "partial"`.
- `modern`: optional, also in a room, for a program written in our time and not in that of the Alto, by us or by others: the year it was
  written, `"2026"`. The card is labelled Modern, 2026. Such a demo has the topic `modern` and no other, so that the other filters show only
  what is of the time of the Alto. What is not a year is a problem: `the run runs/x.json says modern true: it is the year its program was written, as "2026"`.
- `entry`: optional, also in a room, the name of the entry of the Encyclopedia that tells the story of the program, `"pygmalion"` for
  `resources/help/encyclopedia/pygmalion.html`. The card in the lobby and in the iOS app leads to it with Its story, and so does the page of the demo.
- `commands`: optional, a list of alternatives the user may type, each `{"label": "Start Smalltalk-76", "text":
  "resume xmsmall.boot"}`, both strings and not empty; none when absent. `room.html` shows
  those that no step of the help types under More commands, each with its label and a button: in the card of the Alto, and in a run at the end of Help too. The button, enabled once the Altos run, types the text and
  RETURN through the paste (`PastedText`) and gives the Alto the keyboard. The user presses it
  when the Alto is ready for it: the page never types by itself, nor tells whether the Alto is ready. Other values are a
  problem, which `room.html` and the iOS app say as for the other fields:
  `the run runs/x.json says commands "?": it is a list of commands, each with a label and a text` or
  `the run runs/x.json has command 2 without a label or a text: a command has both, as strings`. A key of a command
  other than `label` and `text` is ignored. Each committed run whose help names the commands that start its program
  gives them, and only them. A text that ends in a backquote, as the Smalltalk-72 lines of `animation` do, types
  Shift+LF before the RETURN: LF runs a Smalltalk-72 line, RETURN only starts a new one. The help names such a
  command without its backquote.
  The games runs (`games`, `gamesb`, `clark-games`) give one command per game or demo on their pack, as
  `dsk-ls.sh` lists it: its name, as `Chess`, or `BootFrom AstroRoids.boot` for a `.boot` file (Executive User's
  Guide, `BootFrom.~`).

A run file only names files, so the runs are committed in `resources/runs/`:

| Run | System | Control RAM | Drive 0 | At the Executive |
|---|---|---|---|---|
| `xmsmall.json` | Alto II XM | 1K | `contralto2/Disks/xmsmall.dsk` | `resume xmsmall.boot` for Smalltalk-76, then the demos shown to Steve Jobs in 1979, typed in the Classes window's bottom pane and run with doit |
| `games.json`, `diag.json`, `bcpl.json`, `nonprog.json`, `bravox54.json` | Alto II XM | 1K | `contralto2/Disks/<name>.dsk` | |
| `astro-roids.json`, `dali-clock.json`, `missile-command.json`, `pinball.json`, `star-wars.json` | Alto II XM | 1K | `contralto2/Disks/games.dsk`, the pack of `games.json` | `BootFrom AstroRoids.boot`, `dali`, `missile`, `Pinball` and `StarWars` |
| `breakout.json`, `galaxian.json`, `invaders.json`, `pac-man.json`, `polish-pong.json`, `pool.json` | Alto II XM | 1K | `contralto2/Disks/games.dsk`, the pack of `games.json` | `breakout`, `BootFrom galaxian.boot`, `Invaders`, `pacman7`, `ppong` and `pool` |
| `blackjack.json` | Alto II XM | 1K | `disks/diablo/good/blackjack.dsk`, built by `fetch-resources.sh` | `BlackJack`, then Return, the space bar, `d` and `s` |
| `iran-wars.json` | Alto II XM | 1K | `disks/diablo/good/netboot-games.dsk44`, the pack of `netboot-games.json` | `BootFrom IranWars.boot` |
| `pac-man-6.json` | Alto II XM | 1K | `disks/diablo/good/gamesb.dsk`, the pack of `gamesb.json` | `Z-PACMAN` |
| `cutie.json`, `life.json`, `mastermind.json`, `maze.json`, `mugshot.json`, `othello.json`, `rubic.json`, `trek-79.json` | Alto II XM | 1K | `contralto2/Disks/games.dsk`, the pack of `games.json` | `cutie`, `Life64`, `MasterMind`, `maze`, `MugShot`, `othello`, `rubic` and `SpaceWar` |
| `turkey.json` | Alto II XM | 1K | `disks/diablo/good/gamesb.dsk`, the pack of `gamesb.json` | `Turkey` |
| `reversi.json` | Alto II XM | 1K | `disks/diablo/good/alto-boots.dsk44`, the pack of `alto-boots.json` | `BootFrom Reversi.boot` |
| `alto-clock.json`, `calculator.json`, `dancing-cube.json`, `globe.json`, `kaleidoscope.json`, `kinetic.json`, `petal.json`, `polygons.json` | Alto II XM | 1K | `contralto2/Disks/games.dsk`, the pack of `games.json` | `aclock`, `calculator`, `dance`, `equinox`, `kal` and `kal60`, `kinetic4`, `BootFrom Petal.Boot` and `polygons` |
| `ti-55.json` | Alto II XM | 1K | `disks/diablo/good/games-alto-files.dsk` | `TI55`, then `12+30` on its keyboard |
| `markup.json`, `neptune.json` | Alto II XM | 1K | `contralto2/Disks/nonprog.dsk`, the pack of `nonprog.json` | `MARKUP` and `Neptune` |
| `icarus.json` | Alto II XM | 1K | `disks/diablo/repaired/stancsl.dsk`, the pack of `stancsl.json` | any name and password, then `icarus2` |
| `optical-mouse.json` | Alto II XM | 3K | `disks/diablo/good/optical-mouse.dsk`, built by `fetch-resources.sh` | `icarus2`, then its menu with the mouse, and `NewMouseRev3` as the name of the drawing |
| `speech-chip.json` | Alto II XM | 1K | `disks/diablo/good/speech-chip.dsk`, built by `fetch-resources.sh` | `icarus2`, then its menu with the mouse, and `synth` as the name of the drawing |
| `sil.json` | Alto II XM | 1K | `disks/diablo/good/sil.dsk`, built by `fetch-resources.sh` from the pack of `stancsl.json` | any name and password, then `Sil OMCircuit.sil`, `Sil OpticalMouse.sil`, `Sil om-fig10.sil` or `Sil` |
| `crttest.json`, `dmt.json`, `madtest.json` | Alto II XM | 1K | `contralto2/Disks/diag.dsk`, the pack of `diag.json` | `CRTTEST`, `BootFrom DMT.BOOT` and `MADTEST` |
| `bravo.json`, `draw.json` | Alto II XM | 1K | `contralto2/Disks/nonprog.dsk`, the pack of `nonprog.json` | `Bravo/e`, Bravo with its own manual, and `DRAW` |
| `crumple.json` | Alto II XM | 1K | `disks/diablo/good/crumple.dsk`, built by `fetch-resources.sh` | `Crumple Secret.txt`, `Crumple/c Secret.txt`, `Type Secret.txt-CY`, `Delete Secret.txt` and `Crumple Secret.txt-CY` |
| `dds.json` | Alto II XM | 1K | `disks/diablo/good/dds.dsk`, built by `fetch-resources.sh` | `Dds`, and `*.memo` after a click on Selspec |
| `fred.json` | Alto II XM | 1K | `disks/diablo/good/fred.dsk`, built by `fetch-resources.sh` | `Fred`, four commands of PrePress, and `Bravo/i` |
| `font-sampler.json` | Alto II XM | 1K | `disks/diablo/good/font-sampler.dsk`, built by `fetch-resources.sh`, Trident 0 `disks/trident/spruce-server.dsk300`, with the Dover | `Bravo/n Fonts.bravo`, and `Spruce print Fonts.press` or `Spruce print CloverCharactersIntro.press` |
| `griffin.json` | Alto II XM | 3K | `disks/diablo/good/griffin.dsk`, built by `fetch-resources.sh` | `Griffin` |
| `gypsy.json` | Alto I | 1K | `disks/diablo/good/gypsy.dsk`, built by `fetch-resources.sh`; `"utilityPort": "hytype"`: the HyType printer | the date `12/18 1200` and `gypsy`; Printer and Start print |
| `kids.json` | Alto II XM | 3K | `disks/diablo/good/kids.dsk`, built by `fetch-resources.sh`, Trident 0 `disks/trident/spruce-server.dsk300`, with the Dover | `Mesa Maze`, `Mesa Puzzle` and `Mesa Math`, each with its answers, and `Spruce/V print Maze.press` |
| `jam.json` | Alto II XM | 3K | `disks/diablo/good/jam.dsk`, built by `fetch-resources.sh` | `JaM`, then its lines, such as `(util.jam) .run` |
| `simmos.json` | Alto II XM | 3K | `disks/diablo/good/simmos.dsk`, built by `fetch-resources.sh` | `Mesa JaM (Util.jam).run (SimMOS.jam).run`, then its lines, such as `(Shift.jam) .run` |
| `basic.json`, `kal.json` | Alto II XM | 3K | `disks/diablo/good/laurel-programs.dsk`, built by `fetch-resources.sh` | `Laurel`, then its command Run with the mouse and `Basic` or `Kal` |
| `poppy.json` | Alto II XM | 1K | `disks/diablo/good/poppy.dsk`, built by `fetch-resources.sh` | `RunMesa Poppy.image` |
| `cholla.json` | Alto II XM | 3K | `disks/diablo/good/cholla.dsk`, built by `fetch-resources.sh` | `Login`, `Alan`, `alto` and `RunMesa Cholla.image`; on 1K it misses clicks |
| `ugh.json` | Alto II XM | 1K | `disks/diablo/good/ugh.dsk`, built by `fetch-resources.sh` | `UGH`, then its commands: letters typed or chords of the keyset |
| `ale.json` | Alto II XM | 3K | `disks/diablo/good/ale.dsk`, built by `fetch-resources.sh` | `ALE`, then Ctrl+I and `Details.ale`, the mouse and the keyset; on 1K it falls into Swat |
| `loom.json` | Alto II XM | 3K | `disks/diablo/good/loom.dsk`, built by `fetch-resources.sh` | `RunMesa Tools.image loomtool`, then the mouse and the names of its fields; on 1K it has not enough memory |
| `viewdata.json` | Alto II XM | 1K | `disks/diablo/good/viewdata.dsk`, built by `fetch-resources.sh` | `ViewData`, then RETURN four times |
| `menuedit.json` | Alto II XM | 1K | `disks/diablo/good/menuedit.dsk`, built by `fetch-resources.sh` | `MenuEdit`, two `Bcpl`, `Bldr` and `Lamp` |
| `tajo.json` | Alto II XM | 3K | `disks/diablo/good/tajo.dsk`, built by `fetch-resources.sh` | `Mesa.image SmallAltoTajo Blow`, then the mouse; on 1K it is slower |
| `fog.json` | Alto II XM | 1K | `disks/diablo/good/fog.dsk`, built by `fetch-resources.sh` | `Laurel`, then its commands Get and Run with the mouse, and `Hare.txt` and `Fog` |
| `laurel-jam.json` | Alto II XM | 3K | `disks/diablo/good/laurel-jam.dsk`, built by `fetch-resources.sh` | `Laurel`, then its commands Display and Run with the mouse, `JaM`, and the letter given to it with Shift |
| `mockingbird.json` | Alto II XM | 3K | `disks/diablo/mockingbird.dsk44`, built by `./build-mockingbird-pack.sh` | `Mesa.image music.bcd ballgame`, then `demo` as the name of another score |
| `straw.json` | Alto II XM | 3K | `disks/diablo/straw.dsk44`, built by `./build-straw-pack.sh` | `Mesa.image Straw`, then the mouse, and `Page.press` to save the page |
| `beads.json` | Alto II XM | 3K | `disks/diablo/beads.dsk44`, built by `./build-beads-pack.sh` | `Mesa beads`, then `noop2` and its answers, `nnmny`, and `half` for a larger drawing |
| `tex.json` | Alto II XM | 3K | `disks/diablo/tex.dsk44`, built by `./build-tex-pack.sh` | `Mesa.image Tex`, then `\input demo`, `\input math`, a line of text and `\end` |
| `pygmalion.json` | Alto I | 1K | `disks/diablo/good/pygmalion.dsk`, built by `fetch-resources.sh` | the date `12/18 1200`, `smalltalk`, `junta`, and Pygmalion with `filin 'start.st'` and `init` |
| `shazam.json` | Alto I | 1K | `disks/diablo/shazam.dsk`, built by `./build-shazam-pack.sh` | the date `12/18 1200`, `RAMLOAD/N NLRGCODE.MB/F 20/S 0/V`, `RESUME ASMALL.SV`, and SHAZAM with `init` and `movie 1` |
| `poplar.json` | Alto II XM | 1K | `disks/diablo/poplar.dsk44`, built by `./build-poplar-pack.sh` | `Mesa Poplar`, then a phrase cut into words and put in order, a date, a file and a list with no end |
| `bounce.json` | Alto II XM | 1K | `disks/diablo/bounce.dsk`, built by `./build-bounce-pack.sh` | `Bounce`, then shoves of the mouse, left Shift and F3 to leave, and `Type bounce.c` |
| `wopr.json` | Alto II XM | 1K | `disks/diablo/wopr.dsk`, built by `./build-wopr-pack.sh` | `WOPR`, N and Q, and `Type wopr.c`; with a loudspeaker |
| `animation.json` | Alto I | 1K | `contralto2/Disks/animation.dsk` | the date `12/18 1200`, `@a`, then `resume asmall.sv` for Smalltalk-72 |
| `music.json` | Alto I | 1K | `contralto2/Disks/music.dsk` | the date `12/18 1200`, `@hh`, `resume hh.sv2`, then `hh p` and LF (Down arrow) in Smalltalk-72 |
| `twang.json` | Alto I | 1K | `contralto2/Disks/music.dsk` | the date `12/18 1200`, `@f`, `resume ftest.sv2`, then the fugue with `filin 'fuga10.mu'` and `fuga10 p`, and the curves of its sound with `cello edit` |
| `score-editor.json` | Alto I | 1K | `contralto2/Disks/music.dsk` | the date `12/18 1200`, `@e`, `resume emusic.sv2`, `filin 'singlekbd'`, then a song written with the mouse, kept with `filout` and read with `filin` |
| `sampling-music.json` | Alto I | 1K | `contralto2/Disks/music.dsk` | the date `12/18 1200`, `@m`, `resume music.sv2`, `filin 'singlekbd'`, then the fugue with `filin 'fuga10.mu'` and `fuga10 p` |
| `chrisrock.json` | Alto I | 1K | `contralto2/Disks/music.dsk` | the date `12/18 1200`, `@cj`, `resume chrisrock.sv2`, two orders that do without the organ keyboard, then `cj4 p` |
| `feasting.json` | Alto I | 1K | `contralto2/Disks/music.dsk` | the date `12/18 1200`, `@fst`, `resume feasting.sv2`, two orders that do without the organ keyboard, one that corrects the end of the fourth voice, then `feast p` |
| `fbrand3.json` | Alto I | 1K | `contralto2/Disks/music.dsk` | the date `12/18 1200`, `@b3`, `resume fbrand3.sv2`, two orders that do without the organ keyboard, then `brand3 p` |
| `simpulafns.json` | Alto I | 1K | `disks/diablo/good/simpulafns.dsk` | the date `12/18 1200`, `smalltalk` and `junta` for Smalltalk-72, then the listing of SIMPULAFNS, and polygons that take turns |
| `smalltalk-74.json` | Alto II XM | 1K | `disks/diablo/repaired/st76boot.dsk`, that of `st76boot.json` | `resume ooze.sv` for Smalltalk-74, then the repair of its menu, a sum, a turtle and the screen of the article of Scientific American, each run with do it |
| `st80-maststlk.json` | Alto II XM | 3K | `disks/diablo/good/maststlk.dsk` | `altost80 altost80feb8.im` |
| `st80-asprstlk.json` | Alto II XM | 3K | `disks/diablo/good/asprstlk.dsk` | `fillram;d80load alto.im` |
| `st80-st80src.json` | Alto II XM | 3K | `disks/diablo/good/st80src.dsk` | `fillram;alto80load alto.im`, or `fillram;alto80load snapshot.im` for its 19-Jan-1981 snapshot |
| `gamesb.json`, `clark-games.json`, `josh.json`, `gsl.json`, `experimental.json`, `os20.16.empty.json`, `st76.json`, `tdisk4.json`, `tdisk8.json`, `diags.json`, `spruce-server.json` | Alto II XM | 1K | `disks/diablo/good/<pack>.dsk` | |
| `bcplprog.json`, `nonprog-bfs.json`, `bravox-bfs.json`, `mesaprog.json`, `proofreader.json`, `ifs.json`, `boggsifsscavdisk.json`, `onedisklily.json` | Alto II XM | 1K | `disks/diablo/good/<pack>.dsk`, converted from the CHM copydisks | |
| `st76boot.json`, `st76experiment.json`, `os12.5.empty.json` | Alto II XM | 1K | `disks/diablo/repaired/<pack>.dsk` | |
| `stancsl.json` | Alto II XM | 1K | `disks/diablo/repaired/stancsl.dsk`, with a damaged page of its Executive repaired by `fetch-resources.sh` | a user name and a password, any of them, then a program |
| `st80.json` | Alto II XM | 1K | `disks/diablo/good/st80.dsk` | `resume small.boot` |
| `animbkup.json` | Alto II XM | 1K | `disks/diablo/good/animbkup.dsk` | the date and time, `12/18 1300`, then `?` |
| `bravox.json` | Alto II XM | 1K | `disks/diablo/good/bravox.dsk` | Bravo X starts by itself |
| `spruce-server-trident.json` | Alto II XM | 1K | `disks/diablo/good/spruce-server.dsk`, Trident 0 `disks/trident/spruce-server.dsk300` | `spruce`: Spruce Server 11.2 shows its banner and goes back to the Executive, as on ContrAlto 2 |
| `ifs-trident.json`, `trident-blank.json` | Alto II XM | 1K | `disks/diablo/good/IFS.dsk`, Trident 0 a blank T-80 or a blank T-300 | `tfu certify 1` and `ok`, `tfu erase` and `ok`, `tfu directory` |
| `ivy.json` | Alto II XM | 1K | `disks/diablo/good/IFS.dsk`, Trident 0 `disks/trident/ivy.dsk300`, which `./build-ivy-pack.sh` builds | `SetTime/mz` with a date of 1984, then `IFS`: the file and mail server Ivy, host 3 |
| `spruce-server-two-packs.json` | Alto II XM | 1K | `disks/diablo/good/spruce-server-1.dsk`, drive 1 `spruce-server-2.dsk` | |
| `spruce-print.json`, `orbittest.json` | Alto II XM | 1K | `disks/diablo/good/spruce-server-1.dsk`, drive 1 `spruce-server-2.dsk`; `"printer": "dover"`: the Orbit board and a Dover | `Spruce print align.press`; `orbittest`, then a test number |
| `symmetry.json` | Alto II XM | 1K | `disks/diablo/good/symmetry.dsk`, built by `fetch-resources.sh`, Trident 0 `disks/trident/spruce-server.dsk300`, with the Dover | `Spruce print` and `xxx-1.press`, `xxx-p4m.press` or `yyy-p4-a.press`, or `@Groups.cm@` |
| `johnsson-3kramtest.json` | Alto II XM | 1K | `disks/diablo/good/Johnsson-3KRamTest-DP0.dsk`, drive 1 `Johnsson-3KRamTest-DP1.dsk`, converted together from the CHM copydisks of one file system | |
| `mesa5.json` | Alto II XM | 1K | `disks/diablo/good/Mesa5-DP0.dsk44`, drive 1 `Mesa5-DP1.dsk44`, Diablo 44, split by drive from the CHM copydisk of one file system on two drives | |
| `xmst76.json`, `diablo44-blank.json` | Alto II XM | 1K | `disks/diablo/good/<pack>.dsk44`, Diablo 44 | `resume xmsmall.boot` for Smalltalk-76 |
| `st76-boots.json` | Alto II XM | 1K | `disks/diablo/good/st76-boots.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the CHM boot files `QuickSilver.boot`, `calendar.boot` and `xmcalendar.boot` | |
| `alto-boots.json` | Alto II XM | 1K | `disks/diablo/good/alto-boots.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the 45 loose CHM Alto boot files that no other pack has, most of them from `Io/Murray` | |
| `keytest.json` | Alto II XM | 1K | `disks/diablo/good/alto-boots.dsk44`, the pack of `alto-boots.json` | `BootFrom KeyTest.boot`, which draws the Alto's keyboard and blackens each key while it is held |
| `netboot-games.json` | Alto II XM | 1K | `disks/diablo/good/netboot-games.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the 9 boot files of bitsavers' `Alto_Netboot_Files.zip` that `BootFrom` starts, 1000 to 1016 but MazeWar 1006 and Polish Pong 1017, which show a blank screen | |
| `st80-dec80.json` | Alto II XM | 1K | `disks/diablo/good/st80-dec80.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the files of the CHM copydisk `Smalltalk14.bfs`, a 14-sector pack on two drives | |
| `mesa6.json` | Alto II XM | 1K | `disks/diablo/good/mesa6.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk` and the files of the CHM copydisk `Mesa6-14.bfs`, a 14-sector pack on one drive | |
| `gateway.json` | Alto II XM | 3K | `disks/diablo/good/gateway.dsk44`, Diablo 44, formatted by par with the Alto OS of `os20.16.empty.dsk`, the Mesa Alto Gateway's `Gateway.image` of `Ibis/AltoGateway/Fixed`, `RunMesa.run` and `MesaFont.strike` of `MesaProg.dsk`, `InstallSwat.run`, the 43 Alto boot files of `Io/Murray` and the parameter file `tools/gateway-pack/NewGateway.txt` and the names it answers, `tools/gateway-pack/Pup-Network.directory`; its `hostAddress` is 1, the host the parameter file gives | |
| `cable-diag.json` | Alto II XM | 1K | `contralto2/Disks/diag.dsk` on the UDP cable with no `hostAddress`, so the iOS app asks each device for its station number, for the iOS app only (iOS/README.md, Ethernet) | `Ftp` on both, then on one the other's number and `#`, as `102#`, and `Retrieve DIAG.CM` |

The runs with Pinball (`pinball.json`, `games.json`, `gamesb.json`, `netboot-games.json` and `alto-boots.json`) also have
`"utilityPort": "loudspeaker"`, the loudspeaker Pinball sounds through (see "Sound").

The PROMs of a run with no `roms` come from `restricted/contralto2/ROM/`: the system's folder (`AltoII/U55`... `C3`, or
`AltoI/00_23.BIN`... `37_23.BIN` and `C0_23.BIN`... `C3_23.BIN`, as `Module.systemPROMs` names them) and the dispatch
PROM it names as `dispatch`: `ACSOURCE.OLD`, the Alto II 2KCTL.U3, for the Alto II XM, and `ACSOURCE.NEW`, the Alto I's DP14,
for the Alto I.

### The URL

`room.html` reads its URL once and boots by itself, with no Start button. Its parameter `room` is the run or room file
relative to the page:

```
http://127.0.0.1:8000/room.html?room=runs/st80-maststlk.json
```

With no `room` it boots nothing and fetches nothing: its status says to choose one in the Lobby, which also opens one from the
computer. `alto.html?run=runs/<file>`, the address of a run before, goes to `room.html?room=runs/<file>`.

The page fetches the run, then its PROMs and packs, and starts the Alto of the run's system with its control RAM.
A run that cannot be fetched, is not JSON, names a system other than the Alto I or the Alto II XM or
a control RAM other than 1K or 3K is refused before anything
else is fetched; a missing PROM or pack is named with its folder. Of a run that names its `roms` the page fetches the images from that folder,
`roms/sieve/U55`, and nothing from `restricted/` but its packs.

### The Interim Alto Lobby

`index.html`, the lobby, the root of the site (`http://127.0.0.1:8000/`), shows rooms and runs as cards
in a grid (two columns on a phone, four when it lies). It starts on the Highlights, the rooms and runs that say `"featured": true`; the buttons above the cards
(`#filters`) show All, or those with one icon, and there is a button only for the icons that some card has; Encyclopedia, the cards with an `entry`, has its button there and no icon on the card, which says Its story. `#search` finds the words of a text in the names, the
descriptions and the commands; a card found by a command says which. From the Highlights a search looks in All, until its text is empty; Highlights empties it. A run whose `featured` is not true or
false is left out and its problem shown under the grid (`#runsStatus`), one line a run. A run on the UDP cable
(`"ethernet": "udp"`, which `room.html` refuses) is left out with nothing said (`LauncherRuns`):
the iOS app runs it. Each card shows its screenshot
(No screenshot until one is saved), its name and, except on a phone or in a narrow or low window, its description. A click
anywhere on a card opens `room.html?room=runs/<file>`. The card of a backport (`backport` in its JSON) or of a program of our time (`modern`, with its year) says so in a label of the accent color, before everything else but Its story, the link of a card with an `entry` to the Encyclopedia. Each card, a run's or a room's, draws what the demo has (`LobbyIcons` of `cpp/InterimHost`), with its name
on hover: Ready to use, a room or a run with a snapshot that `snapshots.json` lists as saved; its topics, one or several of Smalltalk, Games, Demos, Office, Network, Programming, Chips, Tests, System and Modern,
the `"topics"` of the JSON of the run or of the room (`["smalltalk", "programming"]`); Sound, a run with
`"playsAudioDAC": true` (its Alto has an audio DAC, which its programs play through) or `"utilityPort": "loudspeaker"`; and Printer, one with `"printer": "dover"` or `"utilityPort": "hytype"`. A new run or room says its own in its JSON. Open… in its header opens a file of the computer;
`room.html` links back to it as Lobby; once its Altos run, the button first asks in a dialog (`#lobbyQuestion`), as the iOS app does and with the
same texts (`BackToLobby` of `cpp/InterimHost`), as they are switched off and lose what they had in memory. Closing the tab or going
Back in the browser asks nothing. The lobby reads `runs/index.json`, the run files as a JSON array, which the build writes with
`tools/list-runs.sh` from `resources/runs/*.json`: a new run file shows up at the next build, with any server,
and the runs and rooms that no longer exist leave the built page.

### The entrance of the public site

The pages of the public site ask their visitor to enter first. `html/entrance.js`, the first script of the Lobby, `room.html`, the museum and the
Encyclopedia, covers the page with a dialog (`#entrance`) that shows `html/entrance.html`: what the programs are, whose they are, and the whole
notice, folded. Only its button Enter closes it, and the browser remembers it (`interimEntered` in its `localStorage`), so each visitor sees it once, whatever
page they open first. A browser that keeps nothing asks each time. `room.html` waits for it (`Entrance.entered`) before it fetches a room, its ROMs and
its disks.

Only a page whose `<html>` has `data-public` asks. The build never writes it: `tools/publish-page.sh` marks the pages of the site it publishes, so a copy that
somebody builds and serves at home asks nothing.

### General help

Using Interim in the lobby's header (`#openHelp`) shows and hides a panel (`#lobbyHelp`), which the × at its top left closes too, with `help/using-interim.html`, the general
help of the apps, only what is particular to the simulator: the drawing of the Alto's keyboard with the key of today for each one, the mouse, the fingers, the keyset, the Altos on the screen, the printed sheets and how to keep the work.
A room has it in its panel. Its link to the keyboard demo opens the run `keytest` in a tab of its own, so a room keeps
running. `interim.css` hides what is only for the iOS app (`.onlyIOS`). It also keeps the text of every button from being selected, here
and in the iOS app, where a touch that selects it types nothing.

### About Interim

The icon before the title of the lobby (`#openInterim`) opens a dialog (`#aboutInterim`) with `help/about-interim.html`: what Interim is,
its version with the day and the commit of the build, its licence, and doors to the museum, a page of its own, the general help and the credits, which
close it, as the × at its top left does. `build-wasm.sh` stamps the version (`tools/stamp-version.sh`); a bare `make` leaves it without day nor commit.

### What the Alto was

Above the rooms, A museum you can use (`#openMuseum`) opens `museum.html`, as in the iOS app: what the Alto was and what was made with it, the text
`help/about.html` in the look of the Encyclopedia, with pictures of `screenshots/`. The page needs no wasm, and its × goes to the lobby. Its links, as those of the
history each help ends with, open in a tab of their own, so a room keeps running.

### Encyclopedia

Encyclopedia in the lobby's header (`#openEncyclopedia`), whose buttons go in a row of their own on a phone, opens `encyclopedia.html`: the list of the
entries, `help/encyclopedia.html`, or with `?entry=<name>` the entry `help/encyclopedia/<name>.html`, and the list when nobody wrote it. The page needs no wasm. Its × goes from an entry to the list and
from the list to the lobby, and its header has the demo of the entry, which opens in another tab. `encyclopedia.css` is its look, white pages on the beige of the Alto's plastic, which the iOS app
uses too. The build copies the pictures to `encyclopedia/pictures/`, beside the page, where the same `src` finds them as in the iOS app.
How to write an entry is in [`resources/help/README.md`](../resources/help/README.md#the-encyclopedia).

### Credits

Credits in the lobby's header (`#openCredits`) unfolds and goes to the panel under the runs (`#credits`) that lists who wrote,
preserved and published the PROMs, packs and manuals: the `Credits` of `cpp/InterimHost`, through the wasm's `credits`,
each with what it gave and its name linked to its site, in a tab of its own. Under it another panel (`#origins`), the `Origins` of
`cpp/InterimHost`, says where each pack and the PROMs come from, one by one: the site, linked to the very file or folder, and what was done to it.
Both are folded when the lobby opens, each unfolds by itself, and a link to `#credits` opens the lobby with the credits unfolded.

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
"snapshots": [{"label": "The Gateway is ready: only SetTime is left", "name": "Gateway ready", "file": "snapshots/time-server.snapshot", "help": "On station 101 type `SetTime`"}]
```

`label` and `file` are required, `name` and `help` are optional; `name` is the short name under the title of each Alto, the `label` by default; `file` is a path relative to `restricted/`, as `drive0` is. One whose
file is not there is not a problem and is not offered: `room.html` asks for the page's `snapshots.json` only when the room
names snapshots, and offers those it lists. `./serve-wasm.sh` writes it at start, every `snapshots/*.snapshot` of
`resources/restricted/` (`tools/list-restricted.sh`), so save them there and start it again.

With one or more, before it fetches any PROM or pack, the page shows where the Altos will be (`#roomChoice`,
`html/start-choice.js`) Start from scratch, in a block of its own with an icon and a line that says what it means, and under it, as Or start from a snapshot, each snapshot with its help. With none it asks nothing and starts from
scratch. While the user chooses, the page fetches the snapshots offered, and shows in each the screen every Alto had as it was
saved (`RoomSnapshot::screens`), black until it arrives, and the description and author it was saved with (`RoomSnapshot::notes`), if any; once the user chooses, it drops the others.
A snapshot that carries the JSON of its room opens in that room, and the page takes its name, help, background and Altos; one
that carries none, in the room of the page.
The page's `readSnapshot` (`RoomSnapshot::refusalFor`) says
whether it opens: one of other hardware than its room, damaged or not fetched is disabled with the reason under it, and the user
chooses again. Then the page fetches the PROMs and the packs only if they are not inside the snapshot, and each Worker opens the
Altos of its lane with `startLaneFromSnapshot`, at the cycle they were saved at, and gives the page the sheets they had printed (`showPrintedPages`). The panel shows the help of that
snapshot, and its description and author, above the room's. The page types nothing for the user.

The lobby shows the rooms first, under the title Rooms with the short help "Spaces with several Altos
connected over Ethernet" beside it, as cards over the runs' grid (`#rooms`), the runs under Runs with
"One Alto", as the iOS app's sections, each title on a strip with the side margins of the cards, lower and in a smaller font on a phone or in a narrow or low
window; with no room it shows neither title. Each room card has its
name linked to `room.html?room=rooms/<file>`, its description, its number of Altos in a circle before its icons. Its thumbnail is the room's `screenshot`, a path in `resources/` as a run's (for example
`screenshots/network-maze-war.png`), or, when the room says none, the screenshot of its first Alto, as on iOS
(`Room::screenshot`), when `screenshots.json` lists it as saved, and "No screenshot" otherwise, as a run's.
A room whose file is wrong is left out and its
problem shown under the grid, as a run's.

```
http://127.0.0.1:8000/room.html?room=rooms/network-battleship.json
http://127.0.0.1:8000/room.html?room=rooms/network-bravo-print.json
http://127.0.0.1:8000/room.html?room=rooms/network-chat.json
http://127.0.0.1:8000/room.html?room=rooms/network-tex.json
http://127.0.0.1:8000/room.html?room=rooms/network-control.json
http://127.0.0.1:8000/room.html?room=rooms/network-etherwatch.json
http://127.0.0.1:8000/room.html?room=rooms/network-telesil.json
http://127.0.0.1:8000/room.html?room=rooms/network-chess.json
http://127.0.0.1:8000/room.html?room=rooms/network-go.json
http://127.0.0.1:8000/room.html?room=rooms/network-ledger.json
http://127.0.0.1:8000/room.html?room=rooms/network-mail.json
http://127.0.0.1:8000/room.html?room=rooms/network-maze-war.json
http://127.0.0.1:8000/room.html?room=rooms/network-messenger.json
http://127.0.0.1:8000/room.html?room=rooms/network-names.json
http://127.0.0.1:8000/room.html?room=rooms/network-grapevine.json
http://127.0.0.1:8000/room.html?room=rooms/network-grapevine-mail.json
http://127.0.0.1:8000/room.html?room=rooms/network-netexec.json
http://127.0.0.1:8000/room.html?room=rooms/network-office.json
http://127.0.0.1:8000/room.html?room=rooms/network-photos.json
http://127.0.0.1:8000/room.html?room=rooms/network-poppy.json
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
Alto IIs on the games disk (the pack `allgames.dsk`) on the cable, as stations 101 and 102, for a game of Maze War, with its
steps in its help. `network-etherwatch.json` puts the same two and an Alto II on the diagnostics disk, station 103, on the
cable: `EtherWatch` on 103, then `A`, lists the packets of the game, one for each step of a player, and sends none.
`network-control.json` puts the Gateway of `time-server.json` and two Alto IIs on `network-watch.dsk` on the cable: GateControl on
station 101 asks the Gateway, and PupWatch on station 102 lists the packets of host `1#1#`.
`network-chat.json` puts two Alto IIs on the non-programmers' disk (the run `nonprog`) on the
cable, for a conversation with Chat, `Chat/S/E` on station 102 and `Chat/E/N 102'#` on station 101 (the `'` quotes the
`#`, a wildcard of the Executive). `network-trek.json` puts two Alto IIs on the games disk on the cable, for a game of
Trek 2.1, `Trek/B` on station 101 and `Trek/KB` on station 102 (`B` starts a ship in the stellar system Sol, `K` makes
it a Klingon). `network-teleswat.json` puts two Alto IIs on the non-programmers' disk on the cable, for Swat on station
101 to debug station 102, whose Swat ESC ESC Ctrl-Y makes a TeleSwat server; its help has the steps.
`network-battleship.json` puts two Alto IIs on the games disk (the run `games`) on the cable, for a game of BattleShip: each
types the address of the other, `102#` and `101#`, in the box under Opponent, so it needs no name server.
`network-telesil.json` puts two Alto IIs on `telesil.dsk44`, built by `./build-telesil-pack.sh`, on the cable: `Ctrl+E` and `L` on station 101 and
`Ctrl+E` and `C` on station 102 connect them, and then both draw on one page.
`network-chess.json` and `network-go.json` put two Alto IIs on the games disk (the run `games`) on the cable, for a game of Chess or
of Go: station 101 gives the address of the other, `102#`, so neither needs a name server. In Chess the address goes
with no Return, so it is not a command of the card.
`network-smalltalk-ftp.json` puts Smalltalk-76 (the run `xmst76`), station 101, and an FTP server on the run `st76`'s
pack, station 102, on the cable: Smalltalk's `FtpDirectory` leaves for `Ftp`, which fetches elf.pic, and comes back to
show it.
`network-print.json` puts the diagnostics disk, station 101, and the print server of the run `spruce-print`,
station 102, on the cable: `Empress` sends it a memo, and its Dover's 2 sheets show in the card of station 102.
`network-bravo-print.json` puts Bravo, on the non-programmers' disk (the run `bravo`), station 101, and the same print
server, station 102, on the cable: `Bravo/e` opens Bravo's manual, and `h`, `@`, `102#`, Esc and RETURN print its 4 pages. These
keys are no command of the card, as Bravo falls into Swat when it gets them before it says `READY`.
`network-ledger.json` puts Ledger, station 101, on `ledger.dsk`, a pack that `fetch-resources.sh` builds, with the 3K control RAM, and the
same print server, station 102, on the cable: Ledger makes the pages of an account book from `Home.data`, invented accounts of ours, and
`Empress` prints them. The letters of Ledger, `p`, `n` and `q`, are no commands of the card, as they go without RETURN.
`network-tex.json` puts the run `tex`, station 101, and a print server, station 102, on the cable: TeX sets three pages, `\end` leaves
them in `demo.press`, and `Empress` sends it to the Dover. This print server is that of the run `spruce-server-trident`, as its T-300
has the fonts of Clover, a Dover of PARC, with Computer Modern among them.
`network-names.json` puts the Gateway and two Alto IIs on the diagnostics disk, stations 101 and 102, on the cable: with
the Gateway in operation and `Ftp` on both, `Adele` and RETURN at 101's FTP User opens the connection that `102#` opens,
as the Gateway looks the name up in the `Pup-Network.directory` of its pack.
`network-grapevine.json` puts the Gateway, on `gateway-net-14.dsk44`, two servers of Grapevine, Chelois, host 41, and Aurora, host 2, and an
Alto II on the non-programmers' disk, station 101, on the cable. `fetch-resources.sh` makes the disks of both servers from
`PrimevalServer.bfs`, and those of Aurora have no registry, as it copies its own from Chelois (`tools/grapevine-pack/`). Chat on station 101 asks
one or the other. From scratch it takes more than an hour and a half of the Altos, so it is a room to open from its snapshot.
`network-grapevine-mail.json` puts that Gateway, one server of Grapevine, host 2, and two Alto IIs with Laurel 6.1, stations 101 and 102, on the cable.
In its snapshot the server is Aurora, with the registry of PARC, and Laurel is open for a visitor and a curator, who write to each other. From scratch the server
is the first one of its network, on `grapevine-first-dp0.dsk`: Mesa's debugger makes its registry, and Chat adds the two users.
`network-netexec.json` puts the Gateway and an Alto II on the diagnostics disk, station 101, on the cable: with the
Gateway in operation, `NetExec` brings the Network Executive over the cable, `?` lists the Gateway's boot files and
`Boggs` and RETURN loads one of them. Its Gateway's pack, `gateway-display-off.dsk44`, is that of the run `gateway` with
the parameter file `tools/gateway-pack/display-off/NewGateway.txt`, which turns the display off as Xerox's own
`NewGateway.txt` does: with the display on, reading a boot file from the Diablo 44 leaves the Ethernet's microcode without
time, some packets go out cut short, and NetExec, which does not check them, loads a broken program.
`network-new-alto.json` puts a Gateway that knows the name Indigo (`gateway-indigo.dsk44`), the IFS file server Indigo, host 3, on `indigo.dsk300`, and an Alto II with the empty pack
`blank.dsk`, station 101, on the cable. Its `bootKeys` hold Backspace and the quote as it is switched on, so it starts NetExec from the Gateway; `NewOs`, which comes the same way, erases
its pack and installs the system, and `NpDisk.cm`, Xerox's list, fetches the programs from Indigo.
`network-messenger.json` puts the Gateway of `network-netexec.json`, an Alto II on the diagnostics disk, station 101, Alan, and one on
`messenger.dsk`, station 102, Adele, on the cable: Adele's Alto runs DMT, the memory test, and when Alan calls it with `Messenger`, which
NetExec loads from the Gateway, its disk starts, and the `eventRFC` of its user.cm starts Messenger there too, which shows the message.
`network-mail.json` puts the Gateway, the IFS file server Ivy (the run `ivy`), host 3, and two Alto IIs on the
non-programmers' disk, Alan's and Adele's, on the cable: Alan writes to Adele with Laurel, Ivy keeps the message and
Adele reads it. Laurel 6 speaks to Ivy's own mail server (MTP), not to Grapevine, because the Gateway's directory gives
the registry `PA` one address, Ivy's mail socket. `network-office.json` adds to them Spruce, the print server with its Dover (the run
`spruce-print`), as host 4, and puts Alan and Adele on `office.dsk`, whose Laurel.Profile, from `tools/office-pack/`, names that printer, `4#`, and the tune that
the loudspeaker plays when a letter comes. Its sixth Alto, the run `gypsy` with its daisy wheel, is not on the cable. `network-poppy.json` has the same Gateway and Ivy, and two Alto IIs with the pack of the run `poppy`: Info
brings `[Ivy]<Poppy>Documentation.Root` over the cable, and its links name other files of Ivy. Poppy writes a new link only in
the local copy of the index, `IvyPoppyDocumentation.Root$+`, and `Ftp` stores that one on Ivy. `network-photos.json` has Ivy with no Gateway, and an Alto II with the pack of the run `alto-boots`, whose
`ShowAIS.boot` reads `[Ivy]<AIS>parc.ais` and the other photographs from Ivy as it draws them: with no Gateway there are no names, so it connects to the address, `3#`. In every room with a cable, the card of each Alto says what that Alto does
in the demo, and its commands type the steps that the room's help gives it, in their order.
`smalltalks.json`, the only room with no cable, puts Smalltalk-72's Animation System (`animation`) on an Alto I,
Smalltalk-74 (`smalltalk-74`) and Smalltalk-76 (`xmsmall`) on an Alto II XM each and Smalltalk-80 (`st80-maststlk`) on an Alto II XM with the 3K control RAM. Each Alto boots its run's
pack and waits for the commands of its run's help, typed on it once it is focused.

`Pup-Network.directory` is what Xerox's `BuildUnivDirectory.run` of 11-Mar-81 (`_cd8_/pup`) compiles, on an Alto, from
`tools/gateway-pack/Pup-Network.txt`, a line for each machine: its name and its address, `Alan = 1#101#`. To compile it
again after changing a name, put both files on a copy of `os20.16.empty.dsk`, on the cable of a Gateway in operation
that already has a directory: the compiler asks the net for the current version, gives the file the next one, and
without an answer writes nothing. It refuses two names for one address, so `tools/gateway-pack/indigo/` has Indigo in the place of Ivy.

`./build-ivy-pack.sh` builds `ivy.dsk300`, Ivy's Trident T-300, which no archive has: four scripts in `tools/ivy-pack/`
type at emulated Altos with no screen what an operator of 1984 typed. TFU certifies a blank pack and IFS makes its file
system on it; then, from another Alto's Chat, the user System enrols Alan and Adele and starts the mail, name and time
servers; then System creates the directory `<Poppy>`, which anyone may read and write, and Ftp stores there the documents of
`poppy-net.dsk`; last, and in the same way, the directory `<AIS>` with the photographs of `photos-net.dsk`. Run it once, after `./fetch-resources.sh`; it takes from 7 to 25 minutes. A pack that lacks only the
documents or the photographs gets only them.

`./build-indigo-pack.sh` builds `indigo.dsk300`, Indigo's Trident T-300, with the two scripts in `tools/indigo-pack/`: TFU and IFS make it as Ivy's, and then, from another Alto's Chat, the
user System enrols Alan and creates the directories `<Alto>`, `<Fonts>`, `<Laurel>`, `<Forms>` and `<AltoFonts>`, where Ftp stores the files of `library.dsk44`. Run it once, after
`./fetch-resources.sh`; it takes from 5 to 20 minutes.

A run file is a room of one Alto too: `room.html` starts it focused and with the keyboard, under the run's name, with
no Overview button, and its description and its help, with the steps and the commands, in the panel. What is wrong with it is
said in the words of `RunJSON`. The lobby opens the runs there:

```
http://127.0.0.1:8000/room.html?room=runs/xmsmall.json
```

From scratch, `room.html` fetches the room, shows its Altos with the splash while it fetches the PROMs of every kind of Alto in it and their packs, and
starts every Alto, each on its own canvas in `#roomScreens`, placed by `RoomStage` (`cpp/InterimHost`):

- A room of two or more starts in the overview (`OverviewArrangement`): every Alto the same size, as large as they all can, with even gaps, the first one focused.
- A key or a button let go out of the page sends it no event, so the page releases all those held on the focused Alto
  when its window loses the focus, and Shift and Ctrl when a key or mouse event says they are up (`modifiersSeen`), as
  after a screenshot's Cmd+Shift+4 that keeps the focus.
- A click on an Alto focuses it, and nothing moves in the overview: its title turns light blue or, with the title bars off, its border is light blue for a second (`showWhereTheFocusGoes`). With an Alto large, the one clicked takes its place, so the large one always has the focus. A click on the focused screen locks the pointer on it, and Esc releases it. A click that
  focuses only focuses: its press, its release and its click reach no Alto and lock no pointer, even when the screens
  move under the mouse. The mouse moves that a browser makes of a tap reach no Alto either (`notePointer`).
- The arrows in the title of an Alto, or Larger and Smaller in its card (`SizeText`), change its size: outward, as large as it can (`FocusArrangement`), the others live below it or on its right, and then alone, filling the window over the panel (not the browser's full screen, which Esc leaves and Bravo needs); inward, back. `RoomStage::canEnlarge` and `canReduce` say which ones show. They skip whole pixels, and the large Alto of a page that would not show it larger so: it goes straight to alone.
- Its story, at the top of the panel (`#roomStory`), in a room or a run with an `entry`, opens it in another tab, so the Altos keep running. A snapshot made before
  its demo had an entry keeps the button.
- The Overview button at the top of the panel (`#roomOverview`, disabled in the overview and hidden in a room of one Alto) goes back to the overview, with the same Alto focused.
- A pinch (`html/room-pinch.js`), with two fingers on a touch screen or on a trackpad, goes one stop, and does not zoom the page: from the overview,
  spreading over an Alto shows it at whole device pixels, then filling the free space, then alone; pinching together goes back. A
  stop that looks the same as the one it leaves is skipped, and so are whole pixels that show the focused Alto less than 1.2
  times as large as the overview does.
- Each Alto has a title (`html/alto-title.js`), the `label` the room file gives it, 38 px tall, down to the screen it touches, black on light blue when it is focused and white on gray otherwise, as long as the short side of its screen, with the name, and under it the name of the snapshot it started from, at its start and the speed and the arrows of its size at its end: above its screen or turned on
  its left, whichever leaves the screens larger; in the overview, turned titles change the rows of the screens only when they are at least 1.1 times as large; with focus, the place is chosen first for the focused Alto and then for the others, all alike. Its name opens and closes the Alto's card, which also closes when its Alto loses the focus; the stickers of the drawn Altos have the arrows too, when they are at least 150 px wide.
- The title of each Alto, focused or not, shows its speed when it is longer than 220 px (`html/alto-speed-bars.js`): a bar for each second, as many as fit up to the last 40, as high as
  its part of real time, light blue at real time and red below it, a dotted line at the average of the bars and the speed now. It
  turns with the title. A title up to 350 px long, as those of a room of six Altos, has the name in up to two lines of a smaller letter and leaves out that of the snapshot; one up to 220 px long, as that of a thumbnail, leaves out the speed too. The Worker of the Alto keeps its
  `SpeedBars` (`cpp/InterimHost`) and `SpeedBarsObject_Emscripten` gives them to `Module.onAltoSpeedBars` once a second; the page draws them.
- Setup (`#roomSetup`, `html/setup.js`) opens at the right before a room runs, with the room dimmed behind, the screens of the snapshot or black, and no Worker until START, which Return answers too. It has the way back, to the starts or to the Lobby, where its values come from, what the snapshot or the demo proposes and is not the user's, with a button that takes it and gives it back, the switches and looks below and Skip Setup next time. A room with snapshots asks first where to start (`html/start-choice.js`), and has there a Setup button only where the user skips Setup. `RoomSetup` (`cpp/InterimHost`) decides when it opens and with which values, and `html/kept-setups.js` keeps in `localStorage` the text of each room, `interim.setup.<file>`, and the values of the last demo, `interim.setup.last`. Its tile in the panel opens it while the room runs, with Done: each change is seen and kept at once, and a snapshot saved carries them. It takes its place beside the room, which shrinks; on a page up to 700 pixels wide it covers the page to start and lies over the room while it runs. The page of one demo never opens it to start.
- Altos, in Setup, chooses what is drawn of each Alto, in the overview and with the focus (`AltoPortrait`): only its screen, at first, or the Alto around its real screen, with its keyboard and mouse or whole, with its cabinet. `AltoDrawing` has the measures and the boxes, once for the web (`html/alto-drawing.js`) and iOS (`AltoDrawingView`); the pages place the drawings as they place the screens. An Alto alone has no drawing. Choosing one goes to the overview (`RoomStage::choosePortrait`).
- The keyboard, the mouse and the first drive of a drawn Alto, each device, drawn or as an icon, and the name of the cable are buttons that open the panel at their part of Using Interim, whichever Alto has the focus, which stays where it is. `RoomStage::helpPlaces` places them (`HelpPlace`: the mouse and the name of the cable get the width of a finger, a drawn device takes its name in, and what an Alto covers of its Dover is the Alto's), `html/help-places.js` makes them, and `data-section` in `using-interim.html` says which parts each one opens. A printer that has sheets, touched anywhere, its tray too, opens a menu with two lines instead, its sheets or its help (`HelpPlace::printsFor`, `html/printer-menu.js`). The copy with only one demo has no such help, nor these buttons.
- Cable and devices, in Setup, only in a room with something to draw, and on at first, until someone chooses, on any page (`RoomStage::isWiringShown`). The devices go under each Alto with their names or, where that would not leave the Altos at least 85% of their size and their whole pixels, beside it without them. It draws around the Altos, in the overview and with the focus, unless one is alone, the Ethernet cable of the room, with a terminator at each end and a transceiver and a drop for each Alto on it, longer for those lower than their neighbours (`CableLevels`), and by each Alto the devices it has, its first drive with a pack too, each Diablo by its model, a 44 with a `.dsk44` pack and a 31 with any other (`RoomSchematic`, which gives them as boxes to paint in order, as the drawing of an Alto, and `html/room-schematic.js`). Where the Altos are drawn, the devices are drawn too: on the base of the monitor, at its right, each with its name on a plate under it and a short wire to its Alto (`DeviceRack::wires`), or, the Diablos of a whole Alto, in its cabinet, and its Trident T-300 on the floor, partly behind the cabinet or whole beside it where there is width to spare (`TridentPlace`, `DeviceRack`, `RoomStage::drawnDevices` and `html/drawn-devices.js`). The glass of each drive that is drawn has a white label with the name of its pack, unless its letters would be too small to read (`PackLabel`). A Dover is behind its Alto and comes out by the left, where its sheets do, as far as the page has width to spare, or goes whole under it where the Altos are as large so (`DoverPlace`); an Alto and its Dover are one `AltoGroup`, which `GroupRows` never splits. Rows of as many Altos as each other stand in columns, unless their Dovers, or T-300s in different columns, leave no width for it. The Altos make room for it.
- Sound of the hardware, in Setup, on at first: the fans, the disks, the HyType and the Dover of the Altos, synthesized (see "Sound"). Off, the loudspeakers and the DACs are still heard.
- Fans and motors, under it, on at first, and only while it is on: what the hardware sounds like all the time, the fans, the disks that just spin and the motors of a Dover that prints. Off, the heads, the HyType, the sheets of the Dover and a disk that starts or stops are still heard.
- Lights of the devices, with Cable and devices: a round light of ours on each drive, loudspeaker and DAC, on the corner of its icon or on its drawing, off at rest, light blue while it reads or sounds and amber while it writes. Circles leave a loudspeaker or a DAC that sounds, under it, the names and the monitors, and the light of a DAC is brighter the louder it is.
  `AltoLights` (`cpp/InterimHost`) takes the work of a frame from `AltoHardwareActivity`, `HeldLights` keeps a short flash long enough to be seen, and the machine calls `Module.onAltoLights` only when a light changes. `RoomStage::lights` places them, and `html/device-lights.js` paints them over the Altos. The first drive, once it has a pack, is an icon by the screen too; With keyboard, which does not draw its cabinet, its light and its name are on the front of the desk (`DriveUnderTheDesk`); a whole Alto has its light always. The lamps the real ones had are in the drawing (`DeviceDrawing`, by the `DeviceState` that `RoomStage::showPower` and the packs give): LOAD, READY, CHECK and POWER of a Diablo, and the green READY of a Trident and of a Dover, dark while their Alto is off.
- Sheets of a printer, with Cable and devices: a small paper with the number of its sheets, on the corner of its icon or on its drawing. In that of a Dover the last eight pile up too, in the box at its left end, each coming in from the right. A button over them opens the menu of the printer or, in the copy with only one demo, the PDF of all, as the card does. `RoomStage::printedSheets` places them (`PrintedSheets`), `html/printer-sheets.js` paints them, and its light stays on while sheets come out (`HeldLights::printed`).
- Paper of a HyType, with Cable and devices, where it is drawn: once it types, its paper rises line by line with a small mark for each letter, and its carriage goes along the line. A new sheet starts blank. The machine calls `Module.onAltoTyping` with the `HyTypeWork` of a frame that typed or recovered a sheet, `RoomStage::typingPlaces` gives the place and `html/hytype-paper.js` paints it. At rest it is blank. Opened from a snapshot, it shows at once the marks of the letters that its sheet had, found in its dots (`HyTypePaper::letters`), older snapshots too. By the screen of an Alto only the light of its icon tells that it types (`HeldLights::typed`).
- Lights of the cable: one on the transceiver of each Alto, amber while it sends, light blue while a packet goes by, whoever it is for, as all hear them all, and red for a moment after a collision (`HeldLights::communicated`). A thin line inside the black of the cable (`RoomSchematic::signalLine`) is on while any transceiver is: light blue, red with a collision (`CableLight`).
- Title bars and Room button, in Setup too, are on at first, and each shows its thing or not, whatever the other switches say. With the three off only the Altos are left on their background, for a picture, with no room kept for anything else. Hidden titles show under the pointer. Where the Altos are drawn, the name of each is on its monitor in place of its title bar, and is the button of its card; Title bars hides it too, and the Altos stay as large.
  Room button (`html/room-button.js`) hides with the round button the other buttons and signs over the room, but not the notice of a halt or of a room that does not start. Once the panel is closed, a line says for two seconds how to bring it back: a finger held still for two seconds, anywhere, or a mouse button held on the background (`html/hold-still.js`), which no Alto gets. The mouse on a card, a title or the notice is for them. Command with Return hides it and brings it back too, except behind an open question.
- Background and Border, under it (`html/room-look.css`), are for pictures too: they show where the display of each Alto ends. Background paints the page behind the Altos
  black, gray, white, beige or with the dither of the Smalltalk desktop, also behind an Alto alone; Original, the choice at first, is the background the room says, or gray when it says none. The Alto has no gray, so its screen always stands out on it.
  Border draws a line of 2 px, black, the choice at first, or white, outside the screen of every Alto and round its title, one piece; None leaves no line around them. The screens do not move, so a screen that takes the whole
  width shows no border at its sides. Neither choice is kept: a room opens on its background, with the black border, ready for a picture.
- The card of an Alto (`html/alto-card.js`), translucent, over its screen's corner, one open at a time, has at its top, always in sight, the × that closes it, its name, its status and its speed, red below real time, and under them Larger and Smaller, those that its size offers, Screenshot and Power off. Then come the steps of the turn, each command with a Type button, the button of the next turn and the commands that no step types; the only Alto of a room has the numbered steps of its help, which Help, in the panel, has too. Below, in parts that fold, open at first, are
  the activity of its hardware (`html/alto-activity.js`, see "Hardware activity"), the printed sheets, if it has a printer (`html/alto-printer.js`),
  and This Alto, with its description, its model, its devices (`InfoText::devices`: sound, printer, Ethernet, Trident packs) and its drives (`html/alto-drives.js`). It opens for any Alto without moving the focus. A command, enabled once every Worker has
  started, focuses its Alto, types the command on it only, through its Worker, as a paste, and gives
  `#roomScreens` the keyboard. The keys, clicks and moves on titles and cards do not reach the Alto.
- The page asks `Module.TurnGuide` (`TurnGuide_Emscripten`) which turn each Alto has, with its title and its steps, and tells it when another turn is chosen; `CurrentTurn` keeps it on iOS too: the current one, or the next of that Alto, or its last one when none is left. `folding-part.js` makes the parts that fold, of the card and of the panel, each with its icon (`icon.js`), its name and a note. `parts-motion.js` moves the parts to their new heights in a quarter of a second when one is folded or unfolded by its title, its body in sight until it is covered; with reduced motion asked of the browser, or in one with no `::details-content`, they change at once. `room-notice.js` shows the status at the bottom left of the room; a message in passing goes after 5 seconds.
- Power off, in the card of an Alto whose run has a power button, turns that Alto off, as its switch did: it loses its memory and keeps its packs, so it asks first. See "Power".
- This Alto, in the card, shows the pack of each Diablo drive. Download asks its Worker for the pack as the Alto has it now, with what it wrote
  (`lanePackImage`). Change… puts a `.dsk` of the computer in the drive while the Alto runs (`laneChangePack`), as on a real one: the
  drive passes through not ready, and the program sees it. A file that is not a pack leaves the one that was there. What the Alto wrote on the pack that comes out is lost, unless it was downloaded first.
  Start from it, offered once the pack of drive 0 has changed, turns that Alto off and on; the others go on. The page's address does not keep that pack.
- Screenshot, in the card, saves the Alto's screen as a PNG named after its run (`<run>.png`, `<room>-<n>.png` in a room).
- Pause, at the top of the panel (`#roomPause`, `html/room-pause.js`), stops every Alto of the room, its sound and its cable, and `#roomPaused` says so in
  the middle of what the panel leaves, and waits for the panel to close where it does not fit, as on a phone. Its Resume, or the one that takes the place of Pause in the panel, goes on from the same cycle: the `RoomClock` of each lane leaves out
  the time it was paused, so no Alto runs to catch up. Nothing held stays pressed, what the keyboard and the mouse do while it is paused goes to no Alto,
  and a command or a pasted text is typed once it goes on. A pack can be changed while it is paused.
- Snapshot, at the top of the panel (`html/save-snapshot.js`), takes the room as it is at that moment and asks its name and what it carries, its disks and its ROMs, all by default, and a description and an author, which may stay empty. Each Worker
  gives the Altos of its lane (`laneSnapshot`), once its cable is silent, and the page joins them with the JSON of the room (`snapshotToSave`). Without the disks it fetches the original packs, to
  keep only what changed; a pack that the server does not have stays whole. The browser downloads the file, `<room>-<date> <time>.snapshot`, and neither the page nor the server keeps it. It says why
  it saves none: an Alto that has halted, or a pack of the computer in a drive that the room has empty, as the room could not open it.
- Open…, only in the lobby, opens a file of the computer (`html/opened-files.js`). A JSON, room or run, starts with its packs from the server. The page keeps its text in
  the tab's `sessionStorage` and loads itself again as `room.html?opened=<file>`, so a reload keeps it; another tab says to open it again.
  A snapshot, known by its first bytes, starts where it was saved in the room it carries (`roomCarriedBy`), which the server need not have, nor its packs, nor the PROMs; Help shows its description and author, if it has them;
  one saved without its disks or its PROMs takes from it those it lacks, and the page puts the disks back in it (`wholeSnapshot`) before the Workers start. The browser keeps the last one opened in its `indexedDB`, as it takes megabytes, and the page is `room.html?snapshot=<file>`.
  One that is damaged, or was saved before snapshots carried their room, is not started, and the status says why.
- The status says why a room is not started ("Not started: ...") and which Altos have no pack in drive 0, so nothing boots on them; an Alto whose run names its `roms` is not one of them, as its ROMs may need no pack.
- On a phone every control of the page and the card is at least 44 px tall, and the page has no bar above the room, whose name is at the top of the panel.
- The Altos move to their new places in 0.3 s when the focus or the stop changes, at once when the window changes its size or the browser asks for reduced motion.
- Each Alto's halt stops only that Alto, and the page keeps the halts in `window.interimHalts`.
- The panel at the right (`#roomPanel`) has the × that closes it, the room's name and, as buttons with an icon, Lobby, Overview, Pause, Snapshot, Setup and Its story, and then three parts that fold, each with its own scroll, or all with one under the header in a window up to 500 pixels high: Description, the room's
  `description`, the description of its text in `help/` (`Module.helpDescription`), the background credit and, in Packs and PROMs, where they come from (`#roomOrigins`, folded), the `Origins` of what its Altos run; Help (`html/help-panel.js`), the rest of the text of `help/rooms/<file>.html`, or of
  `help/runs/<file>.html` for a run. In a run it has the steps, whose buttons, enabled once every Worker has
  started, type the command on its Alto and give it the keyboard. From a snapshot it has the steps left, and those already done are folded under them, as The other steps of the demo (`StepsLeft`). In a room it has the turns: the button of each focuses its Alto and opens its card with the steps of the turn. A room or run without a text there shows the
  `help` of its JSON. Using Interim is the general help (below), folded until the user opens it, which folds Help. On a page up to 700 pixels wide or 500 high Description starts folded. In a window at least 1100 pixels wide and wider than tall the panel stays open beside the room; in a
  smaller one it is closed, and opens over the room, translucent. The round button at the bottom right (`#roomPanelToggle`) opens it and closes it, always from the same place: it stays over the open panel, lit, and the parts of the panel keep its height free at their end, so that the last one can always rise over it. It goes only with an Alto alone over the panel. The Altos make room for the button where one would reach it (`RoomStage::showPanelButton`), and stay where they are while the panel is open over them. The × at its top left (`#closeRoomPanel`), which does not scroll, closes it too, also with Room button off. Closing it gives the keyboard back to the Altos.
- The page shows behind the Altos the room's `backgroundColor`, `backgroundImage` and `backgroundFit`, keys a room file
  says as a run file does (`html/background.js`), gray (`#808080`) when it says none of the first two, black around an image with no color, and its `backgroundCredit` in
  Description. The lobby paints the room's card with its `backgroundColor`, seen where the screenshot does not reach. What the runs say of a background does
  not show in a room.
- A screen with room for less than a tenth above whole device pixels for each Alto point shows them pixel for pixel; any other fills its room.

The PROMs of Xerox of every kind of Alto go in one folder, `/proms`: the names of the Alto I's (`AltoI/NN_23.BIN`,
`AltoI/C0_23.BIN`...) and the Alto II's do not collide and the dispatch PROMs are shared, so no kind needs a folder of
its own. The images that a run names with `roms` go in the folder of that name, `/roms/<folder>`, so each Alto of a room, also of one lane, runs with its own (`InstalledPROMs`), and the page
fetches those of a folder once. Each pack goes at its run's path in MEMFS (`/` + the path relative to `restricted/`), so the paths of every
run of the room resolve unchanged.

The Altos of a room run in Web Workers, one for each lane of the room (`Room::lanes()`, `cpp/InterimShared`): an Alto
with no cable has a lane, and so a Worker, of its own, with its own pacer, so each
Alto runs at real time as long as the device has a core for it; the Altos on the room's cable, when a room says a
`hostAddress`, share one lane, and one Worker runs them as one `CableLane` (`cpp/InterimHost`, chosen by
`LaneTurns`): plugged into the room's `EthernetHub`, in turns of 1000 microcycles, with one pacer, so all run at one
speed. Where the server isolates the page (see "Threads"), that Worker has the help of others, up to one for each Alto and for each core. Measured in
headless Chrome on 4 cores, over the first 60 s: the runs `music` and `xmsmall` in one room, 1.00× for both
Altos (0.93× on the page's one thread before), `smalltalks.json`, with three Altos then, 1.00× for each (0.67× before). A room of more Altos than the device
has cores falls below real time again, each Alto on its own, and its card shows it in red.

- The page (`main.cpp`'s `startRoom`, a `RoomPage_Emscripten`) keeps the `RoomStage`, the room's `lanes()` and the
  speaker; it runs no Alto. For each lane it starts a `room-worker.js` and posts it the room, the lane's
  index, the focused Alto, the PROMs and the packs, copied into the Worker's own MEMFS, which forgets the pack files once its Altos hold them.
- Each Worker loads its own `InterimAppEmscripten.js` and wasm instance (the same files, cached) and starts its lane
  (`startLane`, a `LaneWorker_Emscripten`): an `InterimMachine_Emscripten` for each machine of the lane, stepped
  through `MachineTurns` from the Worker's own main loop (`requestAnimationFrame` where the Worker has it, else
  Emscripten's timer).
- Frames (`PostedDisplay_Emscripten`): at the end of a frame the machine paints
  its screen as RGBA into an `ArrayBuffer` and posts it to the page as a transferable, so no copy crosses threads; the
  page puts it on the machine's canvas and posts the buffer back. Each machine has two buffers: when neither is back,
  the Worker skips painting that frame, so frames go no faster than the page draws them, at the display's rate.
- Threads: the Altos of a cable take each turn at once with `AltoThreads` (`cpp/InterimHost`), whose threads are Web Workers that share the memory of the lane's one. A browser
  shares memory (`SharedArrayBuffer`) only with a page that is isolated from other sites, one served with the headers `Cross-Origin-Opener-Policy: same-origin` and
  `Cross-Origin-Embedder-Policy: require-corp`, its scripts too: `tools/serve-page.py` sends them, and any other server has to. The build makes the wasm twice, `InterimAppEmscripten.js` and, with
  `-pthread`, `InterimAppEmscriptenThreads.js`. `room.html` names `threads` the Worker of a lane of two or more Altos if the page is isolated (`crossOriginIsolated`) and the browser shares memory, and that Worker loads the second one. With no
  headers, or if the second one does not load, it loads the first, and the Altos take their turns one after another. The page itself and the Altos with no cable
  always use the first.
- A host that cannot send those headers, as GitHub Pages: the public site (`data-public`, see "The entrance of the public site") isolates itself with a service
  worker, `html/isolation-worker.js`, that adds them to its pages and its Web Workers. `html/isolation.js` registers it in the Lobby and in `room.html`; a room opened from a link, with no
  worker yet, opens again once by itself. Where the browser takes no worker the Altos take their turns one after another. WebKit, so Safari and every
  browser of iOS, gets none: behind such a worker WebKitGTK 2.52 did not start the Web Workers of a room about half of the times (see also bug 322883 of WebKit).
- Input: the page listens on `#roomScreens`, takes (prevents the
  browser's default of) what an Alto takes (`takesKey`, `takesMouseButton`, never the paste shortcut,
  `isPasteShortcut`, nor a key pressed with Command down, as on iOS) and posts each key, button, move and paste to the Worker of the focused Alto, whose
  `BrowserInput` gives it to that Alto through the Worker's `RoomFocus`. A click that focuses posts the focus to
  every Worker (`MachineFocus`: the page's `RoomStage` tells `Module.onRoomFocus`); the Worker of the Alto that loses
  it releases what the host held down on it.
- Sound: all the Altos of a room are heard, the one with the focus 3 dB louder. Each machine writes in an `AudioSampleBatch` of its own; at the end of
  each frame the Worker posts it (`Module.onAltoSound`: cycles and words) to the page, which writes it into the
  `ResamplingAudioSink` of that Alto in its `RoomSpeakers` (`playAltoSound`) and counts the samples of each Alto in `window.interimSoundSamples`.
- Sound of the hardware: all the Altos of a room are heard too, the one with the focus 3 dB louder. Each machine writes in a `HardwareNoiseBatch` what makes noise in its Alto, with its cycle (`HardwareNoise`); at the end of
  each frame the Worker posts it (`Module.onAltoNoises`), and the page gives it to its `RoomHardwareSound` (`playAltoNoises`) and counts the noises of each Alto in `window.interimHardwareNoises`.
- Speed, activity, halts and printed pages: each machine calls `Module.onAltoSpeed`, `onAltoActivity`,
  `onAltoHalted` and `onAltoPagePrinted` in its Worker, as on the page; `room-worker.js` posts them, and the page calls
  its own with the same arguments. The Worker posts each machine's cycles every frame (`Module.roomCycles` on the
  page).

To add the screenshot of a run or room to its card in the lobby, press Screenshot in the card of the Alto when its screen shows what you want and save
the PNG as `resources/screenshots/<name>.png`, the `screenshot` of its file, then build again (`./build-wasm.sh`), which copies and lists it, and
reload.

### Printer

An Alto with `"printer": "dover"` (`spruce-print.json`, `orbittest.json`) gets the Orbit board and a Dover, and one with `"utilityPort": "hytype"` (`gypsy.json`)
the HyType daisy-wheel printer; the card of either shows the Printer. Its machine keeps the sheets in a `PrintTray` (`cpp/InterimHost`) and hands the
page each one as a PNG (`PrintedPagePNG`, `cpp/InterimPlatform/printing`) through `Module.onAltoPagePrinted(machine,
pages, png)`, `machine` the index of the Alto in its room, 0 for a run's: the card adds a thumbnail, before the others with a Dover
(`Run::lastSheetOnTop`: Spruce prints the last page first, so the last sheet out is the first of the pile) and after them with a HyType, stood up as
the sheet comes out of the printer, with Download PNG (`<run>-page-<n>.png`, `<room>-<n>-page-<p>.png` in a room), and the status says whose card has it.
Download PDF writes every sheet the Alto printed so far, in the order of the thumbnails (`PrintTray::sheetsPrintedBy`), as `<run>.pdf` or `<room>-<n>.pdf`, asked to its Worker (`lanePrintedPagesPDF`, `PrintedPagesPDF`).
A click on any thumbnail opens that same PDF in a new tab, in the browser's own viewer; if the browser does not let the tab open, it downloads it.
A run with another printer, or another device in its utility port, is refused, as `RunJSON` refuses it. `test/browser/printer-test.cpp` and the checks of `interim-browser-tests` test it with a
page made by the test, not a Xerox sheet.

### Power

- The button in the header of the card (`html/alto-card.js`), beside Screenshot, under the Alto's name, says Power off, or Power on when the Alto is off. It is there only when
  `Run::hasPowerButton()`.
- Power off first asks in a dialog (`#powerQuestion`, `html/power-question.js`), with the texts of `PowerOffQuestion` of `cpp/InterimHost`, as the iOS app does. Power on asks nothing.
- An Alto that is off is black, with a Power on button in its middle (`html/alto-off.js`), over its canvas. Any Alto that is off shows it, even one whose
  `power` is `"auto"`, as a snapshot may open one off. A `"button"` Alto shows it from the opening of the room, in place of the splash.
- While it is off, the keys, clicks and commands do not reach it, its activity says Off and its title shows no speed. Power on boots it from its packs and
  removes the message of an Alto that halted.
- `room-worker.js` passes `powerOff` and `powerOn` to `lanePowerOff` and `lanePowerOn`; the other Altos of the lane go on. `Module.onAltoPower` tells the page each Alto's power as
  its lane starts and at each change.
- A pack changed in This Alto leaves each Alto with its power: one that is off stays off, with the new pack, until Power on or Start from it.

## Hardware activity

`room.html` shows, in the card of each Alto, once a frame, what the hardware did in that frame. It answers "is it running or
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
  every cycle once). After each frame `InterimSession` shows the activity to its `InterimMachine_Emscripten`, which hands
  `ActivityJSON` to `Module.onAltoActivity` (one call a frame), and calls `startFrame()`, the one modifier: every other method is a query.
- **What it shows:**
  - Running / Halted (`Alto::isHalted`).
  - The frame's cycles by group (emulator, disk = KSEC + KWD + TRIDENT OUT + TRIDENT IN, Ethernet, memory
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
- **One source:** `ActivityJSON` gives the share of the frame of each group of tasks (`TaskGroup::all`, which the page reads as `Module.taskGroups`, and `AltoHardwareActivity::groupPercent`), every number with its thousands apart (`GroupedDigits`), each task its group and each drive the place of its heads as text
  (`HeadsPlace`). The pages show them as they come. The iOS app's `ActivityReport` takes the shares, the numbers and the places from the same classes.
- **In the card of an Alto** (`html/alto-activity.js`): Running / Halted / Off, a light blue bar for each group of tasks with its name and its part of the frame, the lights and cylinder of DP0 and DP1,
  a row for each Trident drive of its run and the Ethernet task's cycles; "Details", folded, has each task's cycles, the
  MPC, the Nova PC, the head and sector of each drive and the DAC. Every Alto of a room shows its own, focused or not. A closed card draws nothing; one
  that opens draws the last frame, so an Alto that halted says Halted.

## Sound

Only an Alto whose run has `"playsAudioDAC": true` has the audio DAC. The core's `AudioDAC` hands every word the Alto stores at 177776B to an `AudioSink` (Observer) with the cycle of the
store (`writeSample(cycle, sample)`), read from the `CycleClock` of its `AltoHardware` (`AltoHardware::clock()`, the Scheduler's
cycles, 170.068 ns each). The page plays each sample at the time the Alto wrote it, as the hardware does, instead of
assuming a steady 13 kHz as ContrAlto 2's `SDLAudioSink` does. ST-72 Music's FM microcode (music.dsk on the Alto I),
for instance, stores a sample every 449 cycles on average (13.1 kHz, not 13), from 350 to 8064 cycles apart; played at
13 kHz it would sound 13 cents flat and drift 77 ms every 10 s. `InterimSession` connects
the Alto's DAC to an `AudioOutput_Emscripten` through the counter of its `AltoHardwareActivity` and with the Alto's clock; it plays through Web Audio:

An Alto whose run has `"utilityPort": "loudspeaker"` is heard through the same output: the `Loudspeaker` plugged into its
utility port writes a sample each time UTILOUT[9] changes. The two are not mixed: the last sample written, by the DAC or the
loudspeaker, is the one that sounds; no known program uses both.

- `ResamplingAudioSink` (Adapter: `AudioSink` -> levels for the audio device) queues `StampedSample`s (cycle and word)
  in an `AudioSampleQueue`. Unsigned 16-bit mono, 100000B is silence, as ContrAlto 2. `nextLevel()` gives one frame
  of the device, a float in [-1, 1): the newest sample stored by the frame's cycle, held until a later frame reaches
  the next sample's cycle. A sample-and-hold in time, as the DAC holds its word until the next store: samples stored
  between two frames are skipped, silence before the first sample, the last sample while the Alto stores no more.
- `PlaybackClock` gives the Alto cycle of each device frame: it counts in units, as many in a cycle as the device's rate, so a
  frame adds exactly `AltoTiming::CYCLES_PER_SECOND` units, the Alto's 5.88 MHz, with no copy of the number here. It never
  drifts: 17 s at 48 kHz are exactly 99,960,000 cycles.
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
- Every room has an `AudioOutput_Emscripten`, as its hardware sounds: a `SoundMixer` adds the `RoomSpeakers`, a `ResamplingAudioSink` for each Alto, and the `RoomHardwareSound`, which synthesizes the sounds of [`sounds/`](../sounds/README.md) as they are asked for (six Altos take about 7% of the page's thread). It opens an `AudioContext` at the device's rate and a `ScriptProcessorNode` of 2048 frames,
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
