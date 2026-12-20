# InterimHost

Native C++ every host shares: the web page (`Emscripten/`), the iOS app and a Java host to come. It runs the core's
`Alto` at real time, measures its speed, takes its screen to RGBA pixels, its sound to an audio output's levels and its
activity to a panel, with no browser, UIKit or Java API: what is particular to a platform stays in its host
(`Emscripten/InterimEmscripten/InterimEmscripten/` for the browser).
Babel converts only `cpp/Interim`, so it never sees this folder.

- Session: `InterimSession` (Facade) holds the core's `Alto`, built from the PROM images, `AltoSystem`, control RAM and Ethernet host address
  of a run (it holds the ROMs, `InputDevices`, `AudioDAC`, main memory and `AltoHardware`, and runs until it halts), with the
  classes below. Each `step()` asks its `InterimSessionHost` (Bridge) the time, has its `EthernetCable` deliver the packets
  waiting on it, runs the cycles a
  real Alto runs in the time since the previous step, elapses the `PacedInput` by them, then shows the host the frame,
  the speed once a second, the frame's activity and, once, the halt. A host is an Adapter (`Interim_iOS`, `Interim_Emscripten`): it calls
  `step()` from its frame loop (`CADisplayLink`, the browser's main loop), draws `screen()`, feeds `input()` and connects its audio output with
  `connectAudioSink`. `plugIntoCable` plugs the Alto's Ethernet into an `EthernetCable`, a `PacketEncapsulation` whose
  `receivePending()` the session calls before each frame's cycles (`UDPEncapsulation` in `cpp/InterimPlatform` is one);
  until then it is plugged into `NoEthernetCable` (Null Object).
- Screen: `AltoScreen` (interface), `FrameBufferScreen` (its Adapter over the core's `FrameBuffer`), `ScreenRGBA`.
  `ScreenScaling` (Strategy) sizes the screen on a page: `AntialiasedScaling` fills it, `PixelPerfectScaling` gives
  every Alto point the same whole number of pixels. Each also places the screen's view in the page that panels leave
  free: the first fills it, the second keeps the size it has on the whole page, centred across the free page and at its
  top, never off the page; `screenIn` tells where the screen itself is, at the top of its view and centred across it, so
  the room it leaves up and down is all below, where a host can use it, and `screenInView` where it is in a view a host
  already has.
- Panels: `EdgePanels`, the panels a host slides in from the bottom, left or right `Edge` of its page (`PagePoint`,
  `PageSize`, `PageRect`), which are open, where each one and its grip are and the page they leave free, which an
  overlay panel, laid over the page, leaves as it is and a docked one takes from, and resizes them to fit the page;
  `PanelThicknesses` gives the keyboard, keyset and right panels the thicknesses they have on every iPad, 280, 300 and
  360 points, and narrows them with a page narrower than an iPad mini's 744 points, as an iPhone's; `PanelEdge`
  (Strategy, one per edge) does the geometry. `EdgeSwipe` tells the `PanelChange` (Command) a swipe makes: one from an
  edge towards the middle shows its panel, one on an open panel back towards its edge hides it.
  `ButtonRowLayout` puts equal buttons side by side in an area, spacing apart, and finds the column under a point;
  `HeldTouches` holds the button each finger touches and tells its `ButtonListener` when the first finger touches a
  button and when the last lifts.
  `MouseButtonsLayout` puts RED, YELLOW and BLUE side by side in an area, apart by the gaps of the keyboard's keys, and
  finds the button under a point; `MouseButtonTouches` holds the button each finger touches and tells its
  `MouseButtonListener`. `RightPanelLayout` puts the Runs button in a strip across the top of the right panel and the
  info of the run under it, down to the bottom.
  `AltoKeyboardLayout` lays the 61 `AltoKeyCap`s of the Alto's Microswitch keyboard (Alto Hardware Manual, figure 6)
  out in its five rows, the bottom blank key labelled SWAT, frames Abort right of the space bar and tells the keys a
  point holds: the key under it, or left shift and SWAT together on Abort, the chord the Alto OS reads as an abort.
  `AltoKeyTouches` holds the keys each finger touches, releases them when it lifts unless another finger holds them,
  and tells its `AltoKeyListener`. `KeyboardPanelLayout` lays the bottom panel out as a row of Paste, Type (the run's
  commands) and the mouse buttons above the keys, which keep their width; the row keeps the share of the panel it has on the iPad, 52 of 256
  points.
  `KeysetLayout` puts the five keyset keys side by side, 0 at the left to 4 at the right, and finds the key under a
  point; `KeysetTouches` holds the key each finger touches, several at once for a chord, and tells its
  `KeysetListener`.
- Orientation: `EdgePanels` pins a panel, open and docked, even an overlay, until unpinned, which gives it back as it
  was, and `EdgeSwipe` never hides a pinned one. `PageOrientation` (Strategy, `PortraitOrientation` or
  `LandscapeOrientation` by the page's proportions) arranges the panels: on a page wider than tall it pins the right
  one beside the screen, taller than wide it unpins it.
- Info: `InfoArea` finds the largest room the screen leaves in the free page, beside it, below or above it, within a
  margin of 16 points, if it is at least 240 points wide and 120 tall. `InfoText` gives the `InfoLine`s a host shows
  there, as alto.html's header and side panel do: the run's name, its Alto and control RAM, its description and help
  (`MarkedText` splits them into `MarkedRun`s, plain or code, the commands between backticks, as `MarkedText.js`
  does), its drives, and how the iPad's fingers, mouse and keyboard work the Alto. `AltoStatus` keeps the status of the
  Alto: running, at the speed its `SpeedMeter` measures, with a warning below real time, or where it halted.
- Running: `RealTimePacer` (the cycles a real Alto runs in the time since the previous frame), which the session asks
  the `Alto` to run; the `Alto` halts at what is not emulated yet, or at what its microcode does wrong (an undefined
  ALUF, BANKSEL 3, the disk's STROBE without SENDADR or INCRECNO past the last record), and keeps why: running it throws
  nothing.
- Runs: `SystemName` (the core's `AltoSystem` a run names, `AltoISystem` or `AltoIIXMSystem`, with its PROMs, system
  type and main memory), `ControlRAMSize` (`1K` or `3K`, as a run names it).
- Speed: `Speed`, `SpeedMeter`, `SpeedText`.
- Input: `PacedInput` (the core's `InputPacer` and `PastedText`), `HIDKeyCodes` (USB HID usages of the keyboard page
  0x07, as an iPad reports its keys, to `AltoKey` and `KeysetKey`, the keys the web's `KeyboardEventCodes` maps, and
  which are Command, whose shortcuts belong to iPadOS), `MouseEventButtons` (a mouse's left, middle and right buttons,
  numbered as the browser's `MouseEvent.button`, to RED, YELLOW and BLUE, the left one YELLOW with Option; it remembers
  the `MouseButton` each press chose, so the release lets go of that same button; the web and iOS hosts both press
  through it),
  `MouseFollower` (moves the mouse to a point of the screen from where `MouseLocation` reads it, MOUSEX and MOUSEY),
  `HostPointer` (a pointer with a place of its own, as iPadOS's, that shares the mouse with a finger).
- Sound: `StampedSample`, `AudioSampleQueue`, `PlaybackClock`, `ResamplingAudioSink`, and `LockedAudioSink` (Proxy:
  the emulator's thread writes a `ResamplingAudioSink` and an audio device's thread renders it, in the blocks the
  device asks for, one at a time), for a host whose device pulls its frames on a thread of its own, as iOS's
  `AVAudioEngine` does; the web's `ScriptProcessorNode` runs on the page's thread and needs no lock.
- Activity: `AltoHardwareActivity`, `DiabloLights`, `TaskTitle` (the manual's title of each task), `ActivityJSON` (one frame
  for the web panel) and `ActivityText` (the same frame as `InfoLine`s for the iOS info: running or halted, the cycles
  of each task, four a line, the emulator's MPC and the Nova PC, each drive's lit lights and heads, the DAC's samples).
- Runs: `RunCatalogue`, the runs of a `RunFolder` (Strategy; `RunFolderFiles` in `cpp/InterimPlatform` reads a
  folder on the device), sorted by file name as `tools/list-runs.sh` lists them for the web launcher, without
  `index.json`; a run it cannot read is left out and its reason is in `problems()`. `RunJSON` reads a run file
  (`FlatJSONObject`: an object of strings, booleans, null or lists of such objects, flat) into a `Run` with the web's defaults (`Alto II XM`, `1K`,
  host address 42B, no cable, not featured) and refuses with alto.html's words one that is not JSON, has no `drive0`, names an unknown `system` or
  `controlRAM`, says a `hostAddress` that is not 1 to 3 octal digits from 1 to 375, an `ethernet` other than `none` (the default) or `udp`, says a `featured` other than true or false, or `commands` that are not a list of objects, each with a `label` and a `text`, both strings and not empty. A `RunCommand` is one of them: the text it types, its `typed()`, is the `text` and a carriage return, which `PastedText` turns into RETURN, so a host types it with its paste. `RunCommandsCaption` captions the button that types them: `Type` and the text of the one command, or how many there are to choose from in a menu. `RunSelection` is the rows a list of runs shows: the
  featured runs of a `RunCatalogue`, in its order, or all of them once toggled (`toggleTitle()`: `Show all runs (N)`,
  then `Show featured runs`), each with its catalogue index; with no featured run it shows them all and there is
  nothing to toggle. A `Run`
  finds its packs and screenshot in the restricted resources folder (`drive0In`, `screenshotIn`) and asks
  `ResourceFiles` (Strategy; `LocalResourceFiles` looks at the device) whether it is available. `RunText` details a run as the web launcher's chips do. A run's `system` is
  kept as a name, which `SystemName` turns into the `AltoSystem` the session builds its `Alto` from.

Used by `cpp/InterimTests` (its tests are in `src/host/`) and by the Emscripten host. The folder is flat, and so is its
include root (`-I cpp/InterimHost`): `#include "RealTimePacer.hpp"`.
