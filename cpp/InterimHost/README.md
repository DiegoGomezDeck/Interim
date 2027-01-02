# InterimHost

Native C++ every host shares: the web page (`Emscripten/`), the iOS app and, converted to Java, the Java desktop. It runs the core's
`Alto` at real time, measures its speed, takes its screen to RGBA pixels, its sound to an audio output's levels and its
activity to a panel, with no browser, UIKit or Java API: what is particular to a platform stays in its host
(`Emscripten/InterimEmscripten/InterimEmscripten/` for the browser).
Babel converts it too (`com.consultar.interim.host`), except the classes that `InterimBabel` names: the ones with threads, random numbers or bytes of an
image, which each platform has its own way for.

- Session (`session/`): `InterimSession` (Facade) holds the core's `Alto`, built from the PROM images, `AltoSystem`, control RAM, Ethernet host address and `AltoBoards`
  (the Trident controller, the Orbit) of a run (it holds the ROMs, `InputDevices`, their `PacedInput`, `AudioDAC`, main memory
  and `AltoHardware`, and runs until it halts), with the
  classes below. Each `step()` asks its `InterimSessionHost` (Bridge) the time, has its `EthernetCable` deliver the packets
  waiting on it, runs the cycles a
  real Alto runs in the time since the previous step with `Alto::run`, which turns the mouse and holds the keys of its
  `PacedInput` between them, then shows the host the frame,
  the speed once a second, the frame's activity and, once, the halt. A host is an Adapter (`InterimMachine_iOS`, `InterimMachine_Emscripten`, one for each Alto of a room): it calls
  `step()` from its frame loop (`CADisplayLink`, the browser's main loop), draws `screen()`, feeds `input()` and connects its audio output with
  `connectAudioSink`. A new host starts from `InterimMachine`, an abstract class that already tells the time and shows the printed sheets: it fills in `showPower`, `showSheet`
  and the steps of `InterimSessionHost`, and calls `showWhatItStartsWith` (Template Method) once its session is open. `plugAudioDAC` puts the audio DAC in the Alto: without it, what a program stores at 177776B is not heard nor counted. `plugLoudspeaker` plugs its `Loudspeaker` into the Alto's utility port, which has nothing plugged into it until then. `plugIntoCable` plugs the Alto's Ethernet into an `EthernetCable`, a `PacketEncapsulation` whose
  `receivePending()` the session calls before each frame's cycles (`UDPEncapsulation` in `cpp/InterimPlatform` is one);
  until then it is plugged into `NoEthernetCable` (Null Object). `powerOff()` and `powerOn()` turn the Alto off and on alone:
  off, `isOff()`, it is halted for whoever steps it, its screen is black, the packet it was sending is cut
  (`PoweredTransceiver`, a Decorator of the cable's) and those sent to it are lost; on, it is a cold start, the
  way to restart one that hung or halted, with the keys of `holdBootKeys` held down again. What an Alto has only while it is powered, and what follows its cycles, is a
  `PoweredAlto` the session replaces by a new one each time; the session, its `screen()` (`PoweredScreen`), print tray, packs, cable and audio sink stay,
  so a host keeps its pointers to them, but it asks for `machine()`, `input()` and `pointer()` each time it uses them. The session does not
  tell its host it was turned off: the host paints the black screen itself. The session is also a `CycledMachine` (`room/`), the
  three phases of a step apart, for a lane on a cable: `startFrame(startMillis)` (the mouse, the cable's packets),
  `cycle()` (one cycle of the Alto), `endFrame()` (the frame, speed, activity and halt shown), and
  `plugInto` an `EthernetTransceiver`, a port of a room's `EthernetHub`. `saveTo` and `restoreFrom` save and restore
  its Alto alone, off or on (`off`, on in a snapshot that does not say it), with the input still on its way to it, so a session opened from a snapshot has a speed and an activity
  of its own, which start at the snapshot's cycle, and an empty print tray, in which `putBackInPrintTray` puts the sheets printed before, without telling the host. It lets go of the keys and buttons the saved one's
  host held down, as its own host holds none. `missPackets()`, for a host whose room was paused, loses the packets that came meanwhile
  (the cable's `dropPending()`). `MillisClock` is the host's time, which
  `InterimSessionHost` extends.
- Screen (`screen/`): `AltoScreen` (interface), `FrameBufferScreen` (its Adapter over the core's `FrameBuffer`), `ScreenRGBA`, which
  paints it eight points at a time from `EightPointsRGBA`, a table with the RGBA bytes of the 256 values of a byte.
  `ScreenScaling` (Strategy) sizes the screen on a page: `AntialiasedScaling` fills it, `PixelPerfectScaling` gives
  every Alto point the same whole number of pixels. Each also places the screen's view in the page that panels leave
  free: the first fills it, the second keeps the size it has on the whole page, centred in the free page, at its top
  when the free page is shorter than the screen, never off the page; `screenIn` tells where the screen itself is,
  centred in its view, and `screenInView` where it is in a view a host already has.
- Panels (`panels/`): `EdgePanels`, the panels a host slides in from the bottom, left or right `Edge` of its page (`PagePoint`,
  `PageSize`, `PageRect`), which are open, where each one and its grip are and the page they leave free, which an
  overlay panel, laid over the page, leaves as it is and a docked one takes from, and resizes them to fit the page;
  `hold` keeps a panel open against the swipes, beside the room though it is an overlay, or over it, until `release`;
  `uncoveredIn` is what no open panel is over, overlays included, where `PausedSignLayout` puts the sign of a paused room, if it fits;
  `PanelThicknesses` gives the keyboard and keyset panels the thicknesses they have on every iPad, 270 and 290
  points, or 0.6 and 0.45 of the width of the page when that is less, as on an iPhone, the keyset as a row of 94 points along the bottom (`keysetSide`, laid there by `EdgePanels::lay`) when such a page is upright, the keyboard at most 200 points on a page under 500 points high, and the right panel half the short side of the page,
  at least 360 points, or 0.9 of it when it is under 500 points, as an iPhone's, and Setup the same but to enter an upright iPhone, where it covers the page (`setupPanel`); `PanelEdge`
  (Strategy, one per edge) does the geometry. `EdgeSwipe` tells the `PanelChange` (Command) a swipe makes: one from an
  edge towards the middle shows its panel, one on an open panel back towards its edge hides it.
  `ButtonRowLayout` puts equal buttons side by side in an area, spacing apart, and finds the column under a point;
  `HeldTouches` holds the button each finger touches and tells the `ButtonListener` it is given when the first finger touches a
  button and when the last lifts.
  `MouseButtonsLayout` puts RED, YELLOW and BLUE side by side in an area, apart by the gaps of the keyboard's keys, and
  finds the button under a point; `MouseButtonTouches` holds the button each finger touches and tells its
  `MouseButtonListener`. `RightPanelLayout` puts the button that closes the panel and the name of the room across its top, the buttons Lobby, Overview, Pause, Snapshot, Setup, Its story, Keyboard and Keyset under them, up to five in a row and more in two, lower in a low panel,
  and the parts that fold under all, down to the bottom, or to the top of the round button where it shows over the panel. `AppearanceLayout` puts the switches of Setup over its rows, the background and the border last, under a title that folds them, with a line under each setting marked as not the user's, and `RoomButton` has the texts of the switch that hides the room button, its times and how far a finger held still may move.
  `AltoKeyboardLayout` lays the 61 `AltoKeyCap`s of the Alto's Microswitch keyboard out in its five rows,
  each key where Xerox's KeyTest draws it for the Alto I (`KeyTestAlto1.asm` of `Indigo/AltoSource/KEYTEST.DM!1` in the CHM archive), the bottom blank key labelled SWAT, frames Abort right of the space bar and tells the keys a
  point holds: the key under it, or left shift and SWAT together on Abort, the chord the Alto OS reads as an abort.
  `AltoKeyTouches` holds the keys each finger touches, releases them when it lifts unless another finger holds them,
  and tells its `AltoKeyListener`. `KeyboardPanelLayout` lays the bottom panel out as a row of the button that closes it, Paste, Type (the run's
  commands) and the mouse buttons above the keys, which keep their width; the row keeps the share of the panel it has on the iPad, 52 of 256
  points.
  `KeysetLayout` puts the five keyset keys side by side, 0 at the left to 4 at the right, under the button that closes the panel, or at its right in an area more than twice as wide as tall, and finds the key under a
  point; `KeysetTouches` holds the key each finger touches, several at once for a chord, and tells its
  `KeysetListener`.
- Setup (`setup/`): `KeptSetup` is what the device keeps of a room, as the text of a JSON object: the user's `SetupValues`,
  whether they skip Setup, and the proposals they have answered. `RoomSetup` decides with it, the values of the last demo and those that
  the room or the snapshot proposes: which values Setup shows (the user's; else the proposed, the last, Interim's, in that order, but no sound that
  the last demo had off comes back on), whether it asks (the first time, where it is not skipped, and once for each proposal that is not the
  user's) and which settings differ. `SetupText` has its words, web and iOS. `SetupLayout` places the Setup of iOS:
  its header and its foot, with the switch that skips it and START or Done, stay in sight, and what is proposed and the settings scroll between them.
- Info (`panels/`): `InfoText` says the `model` of an Alto, its system and its control RAM, for its card, web and iOS, and gives the `InfoLine`s the iOS app shows of one Alto
  (`MarkedText` splits them into `MarkedRun`s, plain or code, the commands between backticks, which the web pages
  show through `MarkedTextElement_Emscripten`; `ofAltoOfARoom`, or `ofAltoWithoutItsHelp`, where the help of the room or a snapshot has the place of its own), for its card,
  its kind and control RAM, its `devices` (which sound device and which printer it has, or none, its Ethernet host address and the packs of its Trident drives; the web's card shows them too), its description and help, and its drives. `AltoCardLayout` places the parts of the card, the button that closes it at the left of its name and Alone, Screenshot and the power button side by side under them, `PartsStack` puts its parts that fold (`PanelPart`) one under the other, `PartTitleLayout` places the icon, name, detail and chevron of the title of a part, `ActivityLayout` the bars, lamps and details of the hardware activity, `PrintTrayLayout` the row of sheets and Share PDF, and `AppearanceLayout` the choices of Appearance, in the right panel. `TurnGuide` holds the help of a room and its current turn and gives each Alto the title, the steps and the other commands its card shows; its turn is the current one, or its next one, or its last one when none is left. `PageOverHomeIndicator` gives a room the whole height of the page, `PanelGround` takes the ground of a panel from the safe area to the edges of the page, and `PageAboveKeyboard` is the page a room has with the
  keyboard open. `AltoStatus` keeps the status of the
  Alto: running, at the speed its `SpeedMeter` measures, with a warning below real time, or where it halted.
  `SpeedBars` keeps the last 40 `Speed`s of an Alto, one a second, for the graph in its title: a bar each, as high as its
  part of real time, whether it is below real time, and the average of the newest ones. `SpeedBarsLayout`
  places the bars that fit and their dots, and `AltoTitleLayout` the parts of a title: the name at its start, and at its end the bars that fit, the speed now and the arrows of the size; a short title gives the name two lines, and a shorter one leaves out the speed.
- Running (`session/`): `RealTimePacer` (the cycles a real Alto runs in the time since the previous frame), which the session asks
  the `Alto` to run; the `Alto` halts at what is not emulated yet, or at what its microcode does wrong (an undefined
  ALUF, BANKSEL 3, the disk's STROBE without SENDADR or INCRECNO past the last record), and keeps why: running it throws
  nothing.
- Runs (`session/`): `RunAssembly` (the `InterimSession` of a run with its system, control RAM and boards; then the audio DAC, loudspeaker or
  HyType printer it plugs in, the boot keys it holds down, and whether it waits for its power button: a host loads the packs), `SystemName` (the core's `AltoSystem` a run names, `AltoISystem` or `AltoIIXMSystem`, with its PROMs, system
  type and main memory), `ControlRAMSize` (`1K` or `3K`, as a run names it), `BlankTridentGeometry` (the `PackGeometry`
  of the blank Trident pack a run names, `blank T-80` or `blank T-300`), `BootKeyName` (the core's `AltoKey` a run names in its `bootKeys`). `HostAddressProposal` proposes the Ethernet host address a host
  asks for when it starts a run on the cable: the one the run names, or one from 1 to 375B that a `RandomSource`
  (Strategy; `DeviceRandomSource` draws from the device's entropy) draws when the run is on the default 42B, so two
  devices that start the same run propose different stations.
- Speed (`session/`): `Speed`, `SpeedMeter`, `SpeedText`.
- Log (`log/`): what the apps log, one line for each event and never one a second. `LogText` has the texts, each after
  `Interim:`, and `LogSink` (Strategy) is where a platform writes them: `LogSink_iOS` with `os_log`, `LogSink_Emscripten`
  in the browser's console. `RoomLog` logs a room: each Alto that is ready or halts, by its label, the waits of the
  host for the room's lock (it is a `RoomLockObserver`), and, by its `RoomPace`, one line when the room turns slow, after an Alto has
  been below real time for 10 seconds, and one when every Alto has been back in real time for 10 seconds.
- Input (`input/`): the core has the `PacedInput` of an Alto, which `input()` gives (its `InputPacer` and `PastedText`, a `MouseHand`, and the `BootKeys` held down since it was powered on, an Observer of the words the Alto reads from its `Keyboard`; its `InputRest` is their `InputObserver`, so that an Alto nobody touches does not ask them every cycle whether they are at rest), `MouseHand` (the hand on the core's
  `AIMMouse`, whose two encoders MADR.A32 decodes on every MOUSE read with no pacing of its own: it turns them count by
  count, a host move spread over half a field, never faster than a count every two MRT wakeups, 448 cycles, so that
  no count is lost, and an encoder no sooner than an MRT wakeup after the other, or those 448 cycles between a count
  left and one down, as the display and the disk hold MRT up to 373 cycles from one MOUSE read to the next and TX5 adds
  2 to MOUSEY for both at once, also when a move arrives while it still turns the one before; `MouseStroke` is one
  encoder's share of it); here are `HIDKeyCodes` (USB HID usages of the keyboard page
  0x07, as an iPad reports its keys, to `AltoKey` and `KeysetKey`, the keys the web's `KeyboardEventCodes` maps, and
  which are Command, whose shortcuts belong to iPadOS), `MouseEventButtons` (a mouse's left, middle and right buttons,
  numbered as the browser's `MouseEvent.button`, to RED, YELLOW and BLUE, the left one YELLOW with Option; it remembers
  the `MouseButton` each press chose, so the release lets go of that same button; the web and iOS hosts both press
  through it),
  `Trackpad` (the last finger to touch a screen drags the mouse as far as it goes, wherever it touched, and a finger that
  lifts within 300 ms and 16 points of where it touched is a tap, as are several that touch and lift so together; it tells a `TrackpadListener`, Observer; the web host's),
  `FingerTap` (the mouse button that a tap clicks, by its number of fingers),
  `MouseFollower` (moves the mouse to a point of the screen from where `MouseLocation` reads it, MOUSEX and MOUSEY),
  `Pointer` (interface: `moveTo` and `yieldMouse`), `HostPointer` (a `Pointer` with a place of its own, as iPadOS's, that
  shares the mouse with a finger), `NoPointer` (Null Object: a `Pointer` that moves no mouse).
- Sound (`audio/`): `StampedSample`, `AudioSampleQueue`, `PlaybackClock`, `ResamplingAudioSink`, and `LockedAudioSink` (Proxy:
  the emulator's thread writes a `ResamplingAudioSink` and an audio device's thread renders it, in the blocks the
  device asks for, one at a time), for a host whose device pulls its frames on a thread of its own, as iOS's
  `AVAudioEngine` does; the web's `ScriptProcessorNode` runs on the page's thread and needs no lock.
  `AudioSampleBatch` keeps the samples an Alto writes, each with its cycle, until cleared: a Web Worker sends those of
  each of its Altos to the page at the end of each frame, and the page writes them into its `RoomSpeakers`.
  `SoundMixer` adds several `SoundSource`s (Composite), within what a device can play.
  `RoomSpeakers` has a `ResamplingAudioSink` for each Alto of a room and hears them all, the one with the focus 3 dB louder (`FocusLoudness`, which the hardware uses too). A host that uses it connects each session to its `speakerOf(alto)` once, and gives its `RoomFocus` or its `RunningRoom` no speaker: with one, only the focused Alto is heard. `LockedRoomSpeakers` and its `LockedSpeaker`s (Proxies) put it behind one lock.
- Sound of the hardware (`hardwaresound/`): an `InterimSession` tells a `HardwareNoiseSink` (Observer, `connectNoises`) each `HardwareNoise` of its Alto with its cycle: that it runs and with how many Diablo packs, that it is
  switched off, a seek, of a Diablo 31 or of a 44, and the cylinders it crosses (`SeekNoises`, Adapter of the core's `SeekObserver`) a strike of its HyType, that its Dover prints, and each sheet it feeds (`SheetNoises`, Adapter of the core's `SheetObserver`). `AltoHardwareSound` synthesizes from them, one level at a time, what a restored Alto was measured to sound like
  ([`sounds/`](../../sounds/README.md)): `FanSound` and `DiskSound` play their tones from a `Waveform` over a `ShapedNoise`, white noise with the level measured in each octave (`BandLevels`), and `NoiseBursts` the seeks, the heads that come down, the strikes and the two knocks of each sheet. `DoverSound` has the motors and the air of a Dover that prints, made after its forerunner.
  `NoiseSchedule` gives each noise its place in the playback, as `PlaybackClock` does with a sample. An Alto that is not run, as in a pause, is silent; one switched off has its disk brake, and gain speed when it is on again. `AltoVoice` makes each Alto of a room a machine of its own, with its noise, its point of the turn and its pace: with one noise for all, six Altos would add as one six times larger. `RoomHardwareSound` hears all the Altos of a room,
  the one with the focus 3 dB louder, and has two switches: all of it, and only its fans and motors, that is, what sounds without a stop. A disk that brakes or gains speed is heard without them too. The fans and the motors are 6 dB lower than measured, so that they do not cover the heads and the HyType. `HardwareNoiseBatch` is to noises what `AudioSampleBatch` is to samples. `LockedHardwareSound` and its `LockedHardwareNoises` (Proxies) put it behind one lock, for a host whose device renders on a thread of its own. Nothing is known of the sound of a Trident, so it is silent.
- Devices that sound (`audio/`): `Loudspeaker` is a device to plug into the utility port, a `UtilityPortDevice` of the core: it turns UTILOUT[9], the bit
  Pinball toggles for each tone, into samples of the sink the DAC writes, one each time the bit changes. The Alto had no
  loudspeaker of its own; the circuit people built is not documented, so its level (120000B, a quarter of the output's) is a choice.
- Daisy-wheel printer (`hytype/`): `HyTypePrinter` is the Diablo HyType of the Hardware Manual (5.4.1), a `UtilityPortDevice`: each strobe of UTILOUT moves
  its carriage by 1/60 inch, feeds its paper by 1/48 inch, prints a character or restores it. `HyTypePaper` is its continuous
  paper: it draws on a `PrintedPage` at 350 dots an inch, gives a sheet to a `PageSink` each time 11 inches have gone by, and a
  character struck again in the same place spreads by a dot, so what Gypsy strikes eight times comes out bold. `DaisyWheel` has
  the characters, 10 to the inch, from Courier 10 Pitch, under the notice in `COURIER-NOTICE.txt`.
  The manual does not say where the paper sits. The choices: the carriage's left margin is an inch to
  the left of the sheet, which centres Gypsy's text, and the first line is an inch below its top.
  `HyTypeTiming` keeps the program waiting as the real one did, some 30 characters a second: it says at which cycle the hammer strikes, and when the wheel, the carriage
  and the paper are ready again, which the printer answers on the lines of UTILIN. Its times are those of the [maintenance manual of the HyType I](https://ftp.mirrorservice.org/sites/www.bitsavers.org/pdf/diablo/printer/82003_Hytype1Maint_Nov74.pdf)
  (82003, sections 4.4.2, 5.6.2, 5.7.2 and 5.9.2, figure 5-34G and table 1-1), and the place of each character on the wheel is that of its table 5-2. The manual does not give how long the wheel takes to turn nor the carriage to take a short step:
  they are fitted to the 400 ms of a whole line and to the film of Gypsy of 1975 ([`sounds/`](../../sounds/README.md)), a bold letter every 141 ms. The lift of the ribbon and the shorter stroke of a few characters are left out.
  `HyTypeWork` is what it did in a frame, for a host that draws it: the part of the sheet its carriage and its line are at, each `HyTypeStrike` and whether a new sheet came in. `InterimSession::typing` gives it, and a session with no HyType gives one at rest.
- Printed sheets (`printing/`): `SheetPixels` stands a Dover sheet (`cpp/Interim/dover/PrintedPage`) up as the paper comes out, 1-bit rows with 0 for black: the
  first scan-line is the leftmost column and its first bit the bottom pixel. `SheetsPDF` writes sheets, byte by byte to a `ByteSink`, as a PDF 1.4 of Letter
  pages, each sheet's rows an uncompressed 1-bit image placed at its bits per inch from the bottom left corner, not scaled to fit.
  `SheetCountText` says how many sheets an Alto printed.
- Activity (`activity/`): `AltoHardwareActivity`, `DiabloLights`, `TaskTitle` (the name and the manual's title of each task), `TaskGroup` (emulator, disk, display...; `all` lists them in the order a host shows them), `HeadsPlace` (where the heads of a drive are, as text), `ActivityJSON` (one frame
  for the card of the web) and `ActivityReport` (the same frame for the card of the iOS app: an `ActivityGroup` for each bar, with its share of the cycles, an `ActivityDrive`
  for each drive, with its lamps and heads, and the `ActivityDetail`s of the emulator, the tasks and the DAC). `AltoHardwareActivity::groupPercent` gives the shares
  and `GroupedDigits` sets the thousands apart.
- Room (`room/`): `FocusableMachine`, what the focus of a room needs of each of its Altos: the `PacedInput` a host's
  input goes to, the `Pointer` that moves its mouse and the `AudioSink` it is heard through; `InterimSession` is one. `RoomFocus` holds which Alto of a room
  is focused: until it is told, none is, and the host's `input()` goes to `NoMachine` (Null Object), whose
  `PacedInput` no Alto reads, its `pointer()` is a `NoPointer`, and no Alto is heard; `focus(machine)`, the Alto's index in the room, gives the host's
  `input()` and `pointer()` to that Alto only and, if the host gave it an audio sink, connects it to that Alto, the only one heard; the Alto it focused before
  is connected to a `NoAudioSink`, silent, and its `InputPacer` releases every key, mouse button and keyset key the
  host held down on it (`releaseAll`), as if its keyboard and mouse were unplugged. `pause()` gives the input and the pointer to
  `NoMachine` again, releasing the same, until `resume()`;
  the focus may change meanwhile, and `paste(text)` reaches the focused Alto, which types it once its turns come. It starts with none focused: `RoomStage` is the one that starts a room focused on its first Alto. The web and iOS hosts start every run
  as a room of one: they connect their audio output through a `RoomFocus` and their input devices ask it for the
  focused Alto's `input()` at each event; the iPad's `PointerMouse` moves the `RoomFocus`'s `pointer()`.
- Room stage (`room/`): `RoomStage` holds what the web's `room.html` and the iOS app's `RoomScreensView` show of a room: the `RoomStop` (overview, whole pixels, fill, alone) and the
  focused Alto, the first one at the start. A tap focuses an Alto without leaving the stop, so the large one is always the focused one, and does nothing on the focused one or a gap; `enlarge(machine)` and `reduce()`, the arrows of a title, go from the overview to fill and to alone, and back, straight to alone where fill shows it no larger, while `canEnlarge` and `canReduce` say which arrow an Alto has; `spread` and `pinch` go one stop, skipping one that shows
  the same as the stop they leave, as whole pixels do where they would not show the focused Alto 1.2 times as large as the overview: they fill the space there; `toggleAlone` shows one Alto alone and comes back; a room of one has no overview. It tells the room's
  `MachineFocus` of each change of focus. `placement()` is the `ScreenPlacement` of the stop, the frame and title of each Alto it shows, made by a
  `RoomArrangement` (Template Method: it tries the two `TitlePlace`s, `TitleAbove` and `TurnedTitle`, both as long as the short side of the screen, and keeps the one with larger screens, above
  on a tie): `OverviewArrangement` (`GroupRows`, the largest screens that all fit; turned titles change the rows only for screens at least 1.1 times as large), `FocusArrangement` (the focused one as large as its
  `ScreenScaling` lets it, the others in the `ThumbnailRows` below or on its right that leave it larger, their titles all in the place that shows them larger, whatever the focused one's), both with room for the `AltoGroup` of each Alto, itself and its large devices, and the `RowLanes` of the cable and the small ones, and `AloneArrangement` (the whole window). The
  gaps are even on each axis, round each screen with its title: where the Altos are drawn, the name of each is a `NameSticker` on its monitor (`TitleOnTheMonitor`), which takes no space, whether the title bars show or not. `TitleBars` gives the `TitlePlace`s of titles that show or, after `showTitleBars(false)`, their `HiddenTitle`s (Decorator), which take no
  space of the gaps. The screens are as large in both cases. After `showPanelButton(true)` the stage keeps the Altos off the `PanelButton`, at the bottom right of the window: a placement that `reaches` it is made again in the page above it and
  in the one beside it, and the one with larger screens stays. `cardOf` places an Alto's card. `PinchGesture` makes one turn, apart or together, of the scale of a pinch;
  `WheelPinch` does it with the wheel steps a trackpad sends.
- Lights of the devices (`room/`): `AltoLights` is the work (`DeviceWork`) of the drives, the loudspeaker and the DAC of an Alto in a frame, `HeldLights` keeps each light on long enough to be seen and says whether one changed, and
  `RoomStage::lights` gives the place of each (`DeviceLight`), with the `SoundWaves` of those that sound. `RoomStage::printedSheets` gives the place of the sheets of each Dover and, for each Dover and each HyType, of the paper that counts them (`PrintedSheets`), and `RoomStage::typingPlaces` that of the paper and the carriage of each drawn HyType (`TypingPlace`). The light of a transceiver comes from `InterimSession::cableActivity`: the `PoweredTransceiver` between an Alto and its port notes in a `CableActivity` whether words went out, words came in or packets collided in the frame, each Alto its own. `CableLight` puts those of all the transceivers together for the line inside the cable, `RoomSchematic::signalLine`.
- Room turns (`room/`): `MachineTurns` advances the machines of one `RoomLane` (`cpp/InterimShared`) on one thread:
  each `step()` steps every `SteppedMachine` of the lane that has not halted, once, in the lane's order, each with
  its own pacer. A host calls it on once every one has halted, as one may be turned off and on again. A host runs one `MachineTurns`
  for each lane, on its own thread or Web Worker, so Altos with no cable between them run in parallel, while the
  Altos on the room's cable share one lane, in turns that several threads may give (see below). `RoomClock` (Decorator of the host's `MillisClock`) is the time of a room that can be paused:
  it stands still from `pause()` to `resume()` and goes on from there, so no pacer owes the cycles of a pause, and `LaneTurns` gives no turns meanwhile.
- Room cable (`room/`): `CableLane` (Composite, a `SteppedMachine` for `MachineTurns`) is the lane of the room's
  cable (`RoomLane::isOnTheRoomCable`). It adds each of its `CycledMachine`s to the core's `EthernetStations`, which
  owns the room's `EthernetHub` and plugs each `EthernetStation` into a port of its own. Each `step()` asks its `MillisClock` the time once, starts the frame of every machine not halted,
  has the `EthernetStations` run the cycles one `RealTimePacer` owes the lane, in turns of 1000 microcycles, each machine in
  the lane's order and then the hub, and ends every frame. 1000 cycles, 0.17 ms, is what a signal takes to cross the cable (`EthernetHub::PROPAGATION_CYCLES`):
  what an Alto sends in a turn is due after it, so no Alto needs another during its turn, only its own `EthernetHubPort`, which has a clock, what it
  sent and what will arrive. Between two turns the hub carries what was sent (`endTurn`). So the result depends neither on the order of the machines
  nor on the length of the turns (`AltoIIEthernetTest` and `EthernetStationsTest` check it), nor on the threads that give them. It is halted once all its machines are. A snapshot holds the Altos and not what is on
  their cable, so `awaitSilence()` first runs the lane on until no packet is on it, or throws after a second of Alto
  time; `LaneTurns::awaitSilence()` does it for a lane, and nothing for one off the cable.
- Threads of the cable (`room/`): `EthernetStations` has its Altos take each turn through an `EthernetTurns` (Strategy), `OrderedEthernetTurns`, one after another,
  unless a host gives another with `giveTurnsWith`. `AltoThreads` has them take it at once: `countFor` says a thread for each Alto and no more than the processors, one
  of them the lane's own, and each thread takes the next Alto that waits for its turn until none is left. The turn ends when every Alto has had it, and the hub carries what
  was sent on the lane's own thread, so a room ends in the same state as with `OrderedEthernetTurns`, to the last bit. A `TurnBell` tells the threads that a turn starts, and another that it has ended: who waits for it
  yields its processor for 50 µs and then sleeps, so between two frames the threads use none. What an Alto throws in its turn, the lane's thread throws once the turn ends. A frame starts and ends on the
  lane's own thread: an Alto's printed pages wait in a `PageQueue` until its `InterimSession` ends the frame, or until a snapshot, to reach the `PrintTray` and the host.
- Room locks (`room/`): a host whose lanes run on threads of their own touches a room's Altos from its own thread
  (input, focus, pointer) only with the room locked. `RoomLock` (interface, a `BasicLockable` for `std::lock_guard`):
  `LaneLocks` has a `LaneLock` for each lane, which the lane's thread holds while it steps it, and locks them all, in
  the lanes' order, for the host's thread, so that thread waits at most one frame of each lane: a `LaneLock`
  goes to who asks first, so a lane slower than real time, which starts each step as soon as it ends the one before,
  lets the host in between two steps, where a `std::mutex` lets it wait for hundreds; `NoRoomLock` (Null
  Object) locks nothing, for a room whose Altos all run on the host's thread. `TimedRoomLock` (Decorator) tells a
  `RoomLockObserver` of each time the host waited 100 ms or more to lock the room. `LockedMachineFocus` (Decorator of a
  `MachineFocus`) and `LockedRoomPointer` (a `Pointer` that moves the pointer of the Alto a `RoomFocus` focuses now)
  do their work with the room locked, and so does `RoomInput`, what a host with a physical keyboard, a mouse or panels of
  its own gives the focused Alto: the keys by their USB HID usage, those of the panels, the buttons, the pastes and, once a frame,
  the whole points the mouse moved. While Command is held it leaves the keys to the system. Their tests that start threads are in `cpp/InterimTests/src/host/threads/`,
  which the web's wasm, with no threads, leaves out.
- Room runners (`room/`): `RoomRunner` (Strategy) gives the lanes of a room their turns, each through its `LaneTurns`:
  `HostTurns` at each frame of the host, on its thread, with a `NoRoomLock`, and `LaneThreads`, a `LaneThread` for each lane, which holds
  the lane's `LaneLock` while it steps it at the frames of a `FrameTimer` of its own, with the `AltoThreads` of the lane. The host makes those timers, each on a thread of its
  own, and gives the threads of the lane the priority of that one (`FrameTimers`, Abstract Factory): it is all a platform has to give.
- Running room (`room/`): `RoomSessions` are the `InterimSession`s of a room, or of one lane of it, in its order: what its focus, its turns and its cable need of
  them, and which one halted, if any, by its label for whoever cannot go on with it. The three hosts run their Altos through it.
  `RunningRoom` is a room a person watches and works at, apart from its platform: it steps the Altos through the `RoomRunner` it is given, holds the
  `RoomStage`, the `RoomInput` and the pointer of the focused one, pauses and resumes them all, and turns each off and on. A platform gives it a `RunningMachine`
  for each Alto, its `InterimSession` and how it shows its power, and its speaker, clock, lock and runner.
- Room lists (`room/`): `RoomCatalogue` reads the room files of a `RunFolder` (sorted and filtered as
  `RunCatalogue::catalogueFiles` lists run files), each with `RoomJSON`, and leaves
  out, saying why, a room it refuses; the web lobby and the iOS app's list show its rooms before the
  runs. `RoomText` gives what the card of a room says of its Altos: how many they are (`altos`), and the help its JSON gives (`help`), the one of its only Alto in a room of one. `LobbyIcons` gives the `LobbyIcon`s a list draws on a room or a run (`RunCatalogue::room`), in this order: Ready to use when it is
  given snapshots to start it from, its topics, in the order of `RunTopic::all()`, Sound (`playsAudioDAC` or a loudspeaker in the utility port) and Printer (a Dover, or a HyType in the utility port); a
  room has its own topics and the sound and printers of all its Altos, and each host draws an icon by its `name`. `LobbySelection` says which cards the lobby shows, given a `LobbyEntry` of each room and run: it starts on
  Highlights, the ones that say `"featured": true`, or on All with none; `filters()` offers those two, Encyclopedia when a card has an `entry`, and each icon that some card has, `choose` takes one by its `name`, and `search` finds the
  words of a text in the name, the description and the commands of a card, `commandFoundIn` saying in which command. A search leaves the Highlights for All until the text is empty, and choosing them empties it. `Room::isAvailableIn` (`cpp/InterimShared`) says whether the packs of every run of a room are in the
  restricted resources, as `Run` says it of one run. `RunRoom` is the room of a run, as it is now (its host address may have
  been chosen), with the snapshots its file names.
- Lobby cards (`lobby/`): `LobbyCard` is what the card of a room (`ofRoom`) or of a run (`ofRun`) shows: its name,
  description, how many Altos a room has, the entry of the Encyclopedia that tells its story, `LobbyIcon`s, background and screenshot, and, when the app lacks one of its packs, the `note` on
  it and the `explanation` for who chooses it. `LobbyPage` is how many cards a page takes side by side, how wide and how far apart, with the
  widths of the web lobby's `index.html`: large cards of at least 240 points, or, on a page no wider than 700 or no
  taller than 500, as an iPhone's or a small window of an iPad, small ones of at least 160. `LobbyCardShape` is a card of either size, given the height its
  texts need: the proportion of the Alto screen, 606 by 808, with the screenshot on all of it, whole across its width, and
  its texts on a panel over the bottom, which leaves uncovered at least a third of its width (the card gets taller instead). The small one has less space around its texts and no description; `LobbyCardLayout` stacks the texts and puts the traits at the bottom of a
  card, and `WrappedRows` places the traits in as many rows as they need.
- Help (`help/`): `HelpText`, the help of a room or a run, an HTML fragment of `resources/help/` that says step by step
  how to do its demo. `sections()` are the names of the shared texts it includes (`resources/help/shared/`), `with` puts
  them inside, and `html` gives what a host shows (`HelpHTML`): each step with the label of its Alto, and each command as a
  button with the machine it is for and what it types. `StepsLeft` leaves in it, for a room started from a snapshot, the steps still to do, with those already done folded under them. The format is in `resources/help/README.md`.
  `HelpTurns` is the help of a room of several Altos as a script of turns: `room()` its text with a button for each turn in place of the steps, `titleOf` the title of one turn, its place among all, and `stepsOf` its steps and the button of the next. The help of a room of one Alto has no turns: its text shows whole in the panel, and its only turn, Steps, for the card of the Alto, is its first numbered steps (`MainSteps`). `inTheCards()` is what the cards say, from which `MoreCommands` tells what they lack. `TurnOrder` gives the turn that the card of an Alto shows: the current one or its next one, or its last one when none is left. `CurrentTurn` keeps which one is the current, for `TurnGuide` on iOS and for the web.
  `MoreCommands` lists the commands of an Alto that no step types.
  `description()` is its part that says what the demo is, and `withoutDescription()` the rest, how to use it.
  `HelpPage` makes it a whole page for a host with a web view, with the `help` of the JSON when there is no text,
  and the label, the help and the `SnapshotNotes` (the description and author typed by whoever saved it, shown as typed) of the snapshot the room starts from, if any, above it. `descriptionOf` is the page of the description, with the `description` of the JSON first and the background credit and the `Origins` last. `usingInterim()` is the page of the general help,
  `resources/help/using-interim.html`, and `about()` that of the text on the Alto, `resources/help/about.html`, in the look of the Encyclopedia. The page tells its host
  what to type, which demo to open and which site to browse.
- Credits (`credits/`): `Credits` introduces and lists each `Credit`: a site or a person, what it gave and the link to download it from.
  The lobby of the web and the iOS app's `CreditsViewController` show them. `Origins` says of each pack and of the PROMs where that
  very one was taken from (`Origin`): a site of the `Credits`, a link to the file or folder, and what was done to it. Both hosts list them under the
  credits, and `Origins::of(room)`, those of the packs and PROMs of a room, but not of an Alto with ROMs of its own, with the room's name and description. A pack that a run or a room
  names and `Origins` does not know fails `PackOriginsTest`.
- Lobby (`panels/`): `BackToLobby` is what both hosts ask before they go back to the lobby and switch off the Alto of a run or the Altos of a
  room: the question, its warning and the title of its button. `PowerOffQuestion` is what they ask, in the same way, before they power off one Alto from its card.
- Texts that both hosts show: `StartText` (where to start a demo), `SizeText` and, for Java, `AloneText` (`panels/`), `ActivityText` (`activity/`), and `HaltText` (`log/`), which the log and the page of the web share.
- Runs: the run files and their lists are in `cpp/InterimShared` (`Run`, `RunJSON`, `RunCatalogue`,
  `RunText`). `RunCommandsCaption` (`panels/`) captions the button that types a run's commands: `Type` and the text of the one
  command, or how many there are to choose from in a menu. A run's `system` is kept as a name, which `SystemName` turns
  into the `AltoSystem` the session builds its `Alto` from, and its `controlRAM` too, which `ControlRAMSize` turns into
  the control memory.

Used by `cpp/InterimTests` (its tests are in `src/host/`, in the same subfolders) and by the Emscripten host. The
folder is split into subfolders by the decision each hides, as the core is:

- `session/`: running a run's Alto at real time, its speed and the Ethernet cable it is plugged into.
- `log/`: the events the apps log and their texts, and the interface each platform writes them with.
- `screen/`: the Alto's screen as pixels, and its scaling on a page.
- `audio/`: the Alto's samples resampled to an audio output's rate.
- `input/`: what a host's keyboard, mouse and pointer press and move, paced.
- `activity/`: what the Alto's tasks, drives and DAC did in a frame, as a host shows it.
- `room/`: which Alto of a room a host's input goes to and is heard, and where each Alto of a room is on a page.
- `lobby/`: the cards of the lobby and where their parts go, as the iOS app shows them.
- `help/`: the help of a room or a run, its steps and its turns, as every host shows it.
- `printing/`: the sheets an Alto printed as a PDF.
- `hytype/`: the HyType daisy-wheel printer and its paper.
- `credits/`: who wrote, preserved and published the PROMs, packs and manuals, and where each pack and PROM comes from, as every host shows it.
- `panels/`: the panels and what they show; only iOS lays them out, the web shows `MarkedText` too.

The include root is the folder itself (`-I cpp/InterimHost`): `#include "panels/EdgePanels.hpp"`. The host's `audio/`,
`input/` and `activity/` sit beside the core's folders of the same names, with no header name in common:
`#include "audio/ResamplingAudioSink.hpp"` is the host's, `#include "audio/AudioSink.hpp"` the core's. The runs of
`cpp/InterimShared` (`-I cpp/InterimShared`) are included flat: `#include "Run.hpp"`.
