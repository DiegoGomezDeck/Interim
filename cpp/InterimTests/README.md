# InterimTests

C++ unit tests of Interim (`cpp/Interim`), of the runs every host shares (`cpp/InterimShared`), of its platform code
(`cpp/InterimPlatform`) and of the host code every host shares (`cpp/InterimHost`), with
[doctest](third-party/doctest/VERSION.txt). This folder is a sibling of `cpp/Interim`, so Babel never sees it.

## Run

- Xcode: open `xcode/InterimTests.xcodeproj`, Product > Test (⌘U). The test scheme has Address and Undefined
  Behavior sanitizers on. Failures appear at their line; the full report is in the console.
  `cpp/Interim`, `cpp/InterimShared`, `cpp/InterimPlatform`, `cpp/InterimHost`, `src/` and `xcode/adapter/` are synchronized folders: new files appear and
  build with no project change.
- Command line (macOS, Linux): `make` (debug, AddressSanitizer and UndefinedBehaviorSanitizer on),
  `make MODE=release`, `make test ARGS='-tc="Word16*"'` for a subset (`ARGS=--help` lists doctest's options).
  `make` runs every test; `make test ARGS='-tse=acceptance*'` only the unit tests and `make test ARGS='-ts=acceptance*'`
  only the acceptance tests, as `./test.sh` and `./test-acceptance.sh` do at the repository root. The acceptance test
  cases that run for twenty seconds or more in release are in doctest's `acceptance-long` suite
  (`* doctest::test_suite(LongAcceptanceTests::SUITE)`), which those scripts start first, so they do not end the run alone.
  `make PLATFORM=wasm` refuses: the wasm unit tests run in Chrome, with `./test-wasm.sh` at the repository root.
  Linux needs clang with libc++ (Ubuntu: `clang libc++-dev libc++abi-dev libclang-rt-dev`).
- Outputs go to `build/InterimTests/<platform>-<mode>/` at the repository root.

## Layout

- `src/<folder>/<Class>Test.cpp`: the tests, mirroring the folders of `cpp/Interim`.
- `src/fakes/`: test doubles shared by several tests. `src/platform/`: the tests of `cpp/InterimPlatform`
  (`PROMImageFiles`, `DiskPackFile`, `UDPEncapsulation` over 127.0.0.1, `PNGEncoder`, `FrameBufferPNGFile`). A test that writes files does it in a `TemporaryFolder`, its own and gone at its end, as
  the tests run in parallel.
- `src/host/`: the tests of `cpp/InterimHost`, and `src/shared/` those of `cpp/InterimShared`. The Emscripten host's
  doctest suite builds both, so they also run in Chrome (`./test-wasm.sh`).
- `src/acceptance/`: tests on the real Alto II PROM images, in doctest's `acceptance` suite (`TEST_SUITE_BEGIN`). The
  unit tests in the other folders run on fakes and include nothing from it. The acceptance tests look for the images in
  `resources/` at the repository root
  (found from the path of `AltoIIPROMs.cpp` as compiled, or from the `INTERIM_RESOURCES` environment variable) and are
  skipped, with a message, when the images are absent. The acceptance tests check results an Alto shows, never the
  hashes or cycles of an emulator, ContrAlto 2 or Interim itself: text on the screen, which `ScreenText`
  (`cpp/InterimPlatform/screen/`) finds by drawing it with the program's .AL font, values in memory, sector data, samples, the
  microcode a program loads, and the Xerox diagnostics' own verdicts. Their expected values name their source: the
  Hardware Manual, the PROMs and the microcode listings, the programs' files and manuals. `AltoIIDisplayTest` writes
  the Alto screen it boots to as `build/InterimTests/display.png` (`FrameBufferPNGFile` in `cpp/InterimPlatform/images/`).
  `AltoIISmalltalk76Test` types `resume xmsmall.boot` at that Executive through `InputDevices` with a `KeySchedule`,
  boots Smalltalk-76 and writes its screen as `build/InterimTests/smalltalk-76.png`; then it moves the mouse and clicks
  RED and YELLOW, and writes the screen as `build/InterimTests/smalltalk-76-mouse.png`. The boots of tens of millions
  of microcycles print "  20M/60M cycles · 7.1 Mcycles/s · 1.21× real time" every 10 million (`CycleProgress` in
  `src/progress/`): the speed since the boot started (`EmulationSpeed`, timed by `SteadyClock`), against a real Alto's
  170.068 ns microcycle. Only a release build gives a meaningful speed: `./benchmark.sh` builds one and times the
  Executive boot. `AltoIIPastedTextTest` pastes a line into the Executive through `PastedText` and `InputPacer` and
  compares the screen with a typist's who presses each key 50 ms; it writes `build/InterimTests/pasted.png`.
  `AltoIIRAMMicrocodeResultsTest` checks the programs that run microcode they load into the control RAM with WRTRAM
  (NakedLady, Pac-Man) by results, not cycles: the control RAM holds, word for word, the microcode the program's file
  carries (`PackFileWords`, `WrittenMicrocode`), and the emulator task has run from RAM0, so the checks hold whatever
  cycles RDRAM and WRTRAM take. The verdicts of DMT and MADTEST in `AltoIIDiagnosticsTest`, which test the control RAM
  with WRTRAM and RDRAM, are the Xerox diagnostics' own result checks of the same clock stop.
  `AltoIIEthernetTest` puts two Alto IIs on an `EthernetHub` and Ethernet-boots one from a packet the other's microcode
  sends (manual 3.3, 7.1), the Altos and the boot station in turns of the time a signal takes to cross the hub's cable; two Altos whose
  transmitters start in the same microcycle collide, back off as their microcode does and both get their packets
  through (manual 7.2, 7.3). `AltoIIActivityTest` boots xmsmall.dsk with every task's functions and the pack decorated by
  the activity counters (`cpp/Interim/activity/`) and checks, with `AltoIIHashes`, that the processor's state at every
  cycle and the memory are those of the same boot undecorated, and that every cycle is counted once.
  `RoomTrekTest` also saves the network-trek room with both ships in sight, opens the snapshot's bytes in a new room and
  checks that both rooms go on the same (state, screen and pack of each Alto). `SnapshotNamesTest` (`src/snapshot/`)
  lists every name an Alto saves in a snapshot: the names are part of the files people keep, so adding one is an edit of
  that list, and a field that changes its shape goes on being read by its old name.
- `src/host/snapshots/PortsTest.cpp`: a snapshot made in one port opens in the others. Native and WASM both open the
  same `ReferenceSnapshot`, made by the native port with fake PROMs and a made-up pack, and go on from it as from their own, and both
  save the same bytes for the same Alto; `SnapshotPortsTests` does it on iOS. A name added to the state changes
  `ReferenceSnapshot::CONTENT`, never the reference snapshot, which stands for the files people already have.
- `src/demos/`: the runs, rooms and help texts of `resources/`, read as they are in git. They need no ROM nor disk, so they are unit tests.
  So is `MicrocodeROMTest`, which fails when the PROM images of a folder of `resources/roms/` are not those of its source in `microcode/`.
  And `MicrocodeMemoryRefreshTest`, which runs each of them for 512 ticks and checks that no row of the memory chips waits more than 2 milliseconds for its refresh.
- `src/acceptance/AltoIISieveTest.cpp`: runs our microcode of the sieve of Eratosthenes, from `resources/roms/sieve/`, with no disk and no Xerox material, so it always runs. The sieve must be
  that of a reference in C++, with 78,498 primes, the screen must show it, also while it works, and the ticks it counts must be the emulator's cycles.
- `src/acceptance/AltoIIPiTest.cpp`: runs our microcode of pi, from `resources/roms/pi/`, with no disk and no Xerox material, so it always runs. Its 2,035 decimals, in memory and on the screen, must be
  those of a reference in C++ that uses another formula, and while it sums no dot may be out of the picture.
- `src/acceptance/AltoIIMicrocodeSourcesTest.cpp`: assembles Xerox's own sources of the Alto II's microcode with `MuAssembler`, and compares every bit with the PROM images. Skipped when the sources or the images are absent.
- `src/acceptance/AltoFileListingDisksTest.cpp`: lists the files of xmsmall.dsk and games.dsk as `./dsk-ls.sh` does
  (`AltoFileListing` over `cpp/Interim/filesystem/`), skipped when the packs are absent.
- `src/acceptance/AltoIIDiagnosticsTest.cpp`: Xerox diagnostics run from `diag.dsk` (DMT, DiEx, MADTEST, BFSTest), each
  judged by its own verdict on the screen, not by an emulator: `ScreenText` (`cpp/InterimPlatform/screen/`) draws the expected words with
  the diagnostic's .AL font (`ALFont`, the format of the manual's CONVERT instruction, read from the CHM font files under
  `resources/`) and looks for them in the frame buffer. MADTEST (1.4 billion microcycles) and BFSTest (0.9 billion) run
  only with `INTERIM_LONG_TESTS` set: `INTERIM_LONG_TESTS=1 make MODE=release test ARGS='-sf="*Diagnostics*"'`.
- `src/acceptance/AltoIIMesaGatewayTest.cpp`: the Mesa Alto Gateway of 1982 installed and started on `gateway.dsk44`
  with the 3K control RAM and run for 5 billion microcycles, past two of the checks of MESR its MemoryErrorInfo makes
  every 300 seconds; judged by its own log, Gate.Typescript read back from the pack with `PackFileWords`, which says it is
  in operation and has no "Main Memory Error". It runs only with `INTERIM_LONG_TESTS` set (about 200 seconds):
  `INTERIM_LONG_TESTS=1 make MODE=release test ARGS='-sf="*MesaGateway*"'`.
- `src/acceptance/AltoIISprucePressPositionsTest.cpp`: an oracle for the Dover that owes nothing to an emulator: Spruce
  prints `align.press` from spruce-server-1/-2 and the test checks the sheet against the Press file itself, read from the
  second drive with `TwoDiskPack` and `PackFileWords`. `src/press/` reads it: `PressFile` (document, part and font
  directories), `PressPage` and `PressEntity` (the entity list's commands, Press file format 2.1), `SpruceFonts` and
  `SpruceWidths` (the widths and raster boxes of `spruce.fonts`, Spruce's font dictionary), and `PressSheetCheck`
  places each character and rule on a `PrintedSheet` at 384 dots per inch, up to a whole-line shift of the sheet.
  With `INTERIM_LONG_TESTS` set it also checks the 953 characters of the Alto User's Primer's title and contents pages,
  and that the title page's clipped line "This document is for XEROX internal use only" is the Press file's: Spruce only
  checks a raster's bottom against bit 4096, so the tops past it wrap round Orbit's 12-bit y address to the sheet's
  bottom edge, and leaves off the contents page's same line, whose rasters start past it.
- `main.cpp`: command line runner. Its listener `TestCaseProgress` (`src/progress/`) names each test case as it
  starts and tells how long the ones that take a second or more took, so a long run shows it has not hung.
- `xcode/adapter/`: the XCTest runner (`InterimTestsAdapter.mm`) and `XCTestListener`, which reports doctest failures
  to Xcode.

## Writing a test

Copy an existing file in `src/`. Name constants (no bare literals), say where expected values come from,
and check invariants rather than values copied from the code's own output.
