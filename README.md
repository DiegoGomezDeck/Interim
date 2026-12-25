# Interim

A Xerox Alto emulator that aims to run all Alto software and every Smalltalk from 72 to 80. It is named in honour of
Alan Kay, who called the Alto the "interim Dynabook".

## Goals

- Run every known Alto Smalltalk: Smalltalk-72 (Animation and Music), Smalltalk-76 (standard and XM) and the Alto Smalltalk-80 releases.
- Run the rest of the Alto software: Alto OS, BCPL tools, Bravo, Laurel, games.
- One core, three targets: native C++, WebAssembly (Emscripten) and Java (converted with Babel).

## Status

Interim boots the Alto OS and its Executive from Diablo packs and runs:

- Smalltalk-72: the Music System (FM synthesis in microcode, through the audio DAC) and the Animation System, on the Alto I.
- Smalltalk-76 (`resume xmsmall.boot`) and Smalltalk-80 (with the 3K control RAM), on the Alto II XM.
- The packs of Bravo X, Laurel and Draw, Mesa, BCPL and the games (`aclock`, Fly, Invaders, Pinball, Trek...).
- Spruce, the print server, whose Dover prints pages the hosts show and save as PDF.
- Several Altos on one Ethernet cable: Maze War, Trek, Chess, Go, BattleShip, Chat, file transfer, printing and mail (see [Rooms](#rooms)).
- The Mesa Alto Gateway of 1982, a boot, name and time server.
- The Xerox diagnostics DMT, MADTEST, DiEx, BFSTest, TriEx (Trident) and OrbitTest, which pass.

The web page and the iPad and iPhone app offer the same runs, one Alto each, and the same rooms, several Altos at once
(see [Hosts](#hosts)); only the run on the UDP cable, `cable-diag`, is not on the web.

## First steps

The repository has no ROMs, disks or pictures: a fresh clone builds, but has nothing to boot until step 1. Run from the
repository root, in this order:

1. `./fetch-resources.sh` downloads the PROMs and the disk packs and builds the packs that no site has whole. It needs
   git, curl, unzip and a C compiler (on a Mac, the Xcode command line tools), and a few GB of disk.
2. `./build-ivy-pack.sh`, only for the rooms of the server Ivy, `network-mail` and `network-poppy`: it makes the pack of that
   server from the disks of step 1, with clang++ and make. Every other room and run works without it.
3. Then the web page, the iPad and iPhone app, or both:
   - **Web:** `CONTAINER_RUNTIME=docker ./build-wasm.sh MODE=release` (without the variable it needs `em++`), then
     `./serve-wasm.sh`, which needs Python 3, and open `http://127.0.0.1:8000/`. A pack built while it serves needs
     it started again.
   - **iPad and iPhone:** open `iOS/Interim.xcodeproj` in Xcode, choose a simulator or a device and Run (for a device,
     name your team first: see [iOS/README.md](iOS/README.md), Build). The app bundles the packs as it is built, so
     build it again after steps 1 or 2.
4. Choose a room or a run. Its help says step by step what to do and what to see: the Altos boot to the Executive and wait.

### Pictures

The screenshots on the cards ([resources/screenshots/](resources/screenshots/README.md)) and the background images
([resources/backgrounds/](resources/backgrounds/README.md)) are in git. Interim's license covers the two backgrounds with balloons, drawn
for Interim, and none of the other pictures. Some runs have
no screenshot yet, and their card says No screenshot. To add one, press the Screenshot button in the card of its Alto, save the PNG
as `resources/screenshots/<name>.png`, as the `screenshot` of the run or room file says, and build again.

The web page and the iPad and iPhone app take the pictures in as they are built.

### Snapshots you will not have

`resources/restricted/snapshots/` holds rooms saved once their demo was prepared. They have the packs of the room inside,
so they are not in git and no script downloads them. A room or run file names its own in `snapshots`. With them, `room.html`
and the iPad and iPhone app ask as they open the room: Start from scratch, set apart at the top, or one of the snapshots, each with what is left to do and the screen of every Alto. Without them they
ask nothing and start from scratch. A snapshot may say what it is and who made it, a description and an author typed as it is saved, and both show where one is chosen or opened. A snapshot carries the JSON of its room or run and opens in that room, though today's
file says something else. One saved before it did opens as long as the room's hardware is the one it was saved with; if
not, it says what changed. It has the PROMs too, so it opens where there are none, but not the help nor the background image. One saved without its disks has only what changed in each, and one without its PROMs has none: they open
only where those same disks, or the PROMs, are installed, and otherwise say which is missing. `time-server.snapshot` is the room `time-server` after the `UseCurrent!` of its help, and
`network-netexec.snapshot` the room `network-netexec` with its Gateway ready. `network-mail.snapshot` is the room `network-mail` with its mail server and its
Gateway in operation, and Laurel open for Alan and Adele: only the letter is left to write.
`./fetch-resources.sh` keeps them, and `./serve-wasm.sh` lists them as it starts, so start it again after adding one; the app takes them in as it is built.

You can make your own on the iPad and iPhone: Save, in the right panel, keeps every Alto as it is at that moment, packs
included, under the name you give it, and the app offers it the next time you open that room or run. Swipe it to the left
to export it or delete it. On the web: Save a snapshot…, in Info, asks what it carries, its disks and its PROMs, and the browser
downloads it; neither the page nor the server keeps it, and Open a snapshot… starts from it. An exported or downloaded one is a file as those of `resources/restricted/snapshots/`: copy it there and name it
in the `snapshots` of its room or run file, and the web page and the app, built again, offer it as any other.

A snapshot is also a file to hand out, as a Smalltalk image is: Open…, in the lobby of the web, and the folder button in
that of the app open it in the room it carries, with neither that room, nor its packs, nor the PROMs installed. On the iPad and iPhone a tap on it in Files, or
AirDrop, opens it too. It holds Xerox software, so mind whom you give it to.

## Demos

In a room on the web, a click on an Alto focuses it: it grows and takes the keyboard and the mouse. The title of each Alto shows its speed, a bar for each of the last
40 seconds, green at real time and red below it, with dots at their average, and opens its card,
with its description, its speed, what its hardware does (disks, tasks, network), its commands in a list with a ▶ button that types the chosen one on that Alto, the sheets it prints on a Dover, and its
drives, to download a pack with what the Alto wrote or to start it with a `.dsk` of your computer, Screenshot, and Power off, which leaves it black with a Power on button in its middle, to start again one that hangs; the icon of the title shows that Alto alone in
the window, and brings the room back. Pinching on a trackpad or a touch screen goes, a stop at a time, from the overview to whole
pixels, to all the free space and to one Alto alone, and back. Info, in the panel at the right, opens a room or run JSON of your computer. The same panel, on the web and on
the iPad and iPhone, has a box that hides the title bars of all the Altos, for a clean screenshot, and shows them again.

The help of each run and room says step by step what to do, what to see after each step and which disks to get or make first
(the texts are in [resources/help](resources/help/README.md)). In `room.html` it stays open at the right of the room, or
the button Help opens it, and its buttons type each command on the Alto of the step.

Interim is also a small museum of the Alto's software. The Lobby tells what the Alto was and who made it, and each help ends with the history
of what it shows, folded, with links to its sources: Wikipedia, those who made it, videos of the time and manuals.

Using Interim is the help of the page and the app themselves: which key of today is each key of the Alto, in a drawing, and how the mouse, the fingers and
the keyset work. Help in the Lobby shows it, and so does the last part of the panel of a room, folded, on the web and on the iPad and iPhone.

- What Steve Jobs saw of Smalltalk at PARC in 1979, as Dan Ingalls tells it in The Evolution of Smalltalk (2020), in
  Smalltalk-76: the run `xmsmall` inverts a rectangle, outlines the text selections and scrolls by the pixel, the
  last two by changing the running system; the run `st76` has the scrolling too.
- The network: the rooms with a cable, below. `time-server`, `network-netexec` and `network-mail` can start from a
  [snapshot](#snapshots-you-will-not-have) with their servers ready.
- Smalltalk-72: the run `music` plays the Music System; the run `animation` draws with turtles, one of them following the
  mouse, and turns and grows boxes, objects of a class typed there.
- Smalltalk-76 pictures and programs: the run `st76` shows the five pictures of its disk, an elf and a balloon among them;
  the run `st76-boots` starts QuickSilver, a publication layout system, and two calendars.
- Smalltalk-80: the runs `st80-maststlk`, `st80-asprstlk` and `st80-st80src` start three of its images.
- Writing: the runs `nonprog`, `nonprog-bfs` and `proofreader` open Bravo's own manual in Bravo, and their help teaches Bravo in it step by step: undo,
  a paragraph turned into Greek, as in the photo of Bravo in BYTE of September 1981, and a window split in two.
- The Alto of BYTE's article of September 1981: the run `stancsl` is a disk of Stanford's Computer Science Department of that year, with
  Neptune, Draw and Icarus, a program to lay out chips. Its Executive asks for a name and a password, and any will do.
- Drawing: the runs `nonprog`, `gsl`, `bcpl`, `stancsl` and `mesa6` have Draw, and their help teaches it with a picture to draw step by step: lines, curves, brushes,
  dashes and a copy in a mirror, as in the photos of Draw in BYTE of September 1981.
- Printing: the run `spruce-print` prints two sheets on the Dover, to keep as PDF, or as PNG on the web.
- The keyboard: the run `keytest` starts KeyTest, which draws the Alto's keyboard and blackens each key you hold; its help
  has the drawing with the key of today for each one of the Alto.
- Files with the mouse: Neptune, in the runs `nonprog`, `gsl`, `bcpl`, `stancsl`, `mesa5`, `mesa6` and `alto-boots`, copies and deletes the files you
  mark; the help of each one says how.
- Games, each one with its run, its picture and its keys: `pinball`, which sounds, `astro-roids`, `missile-command`, by the later head of software
  at Apple, and `star-wars`, of January 1978, where you fly into the trench of the Death Star. `dali-clock` is a clock whose digits melt.
  `invaders`, `galaxian`, `breakout`, `pac-man`, version 7, and `pac-man-6`, version 6.2, follow the arcade games of their names; `iran-wars` is
  Invaders with OPEC tankers and oil wells; `polish-pong` is a Pong with no paddles, and `pool` a pool table, both played with the mouse.
  `trek-79` is the Star Trek of the 70s for one player; `othello`, `reversi` and `mastermind` play against you; `life` is the Game of Life of
  Conway, `rubic` the cube of Rubik, `cutie` and `turkey` two sliding puzzles, `mugshot` faces in pieces, and `maze` draws mazes and solves them.
- Demos to look at: `globe` is the Earth turning, `alto-clock` a clock with hands, `dancing-cube` a cube of lines, and `kaleidoscope`, `kinetic`, `petal` and
  `polygons` draw figures without end. `calculator` is a pocket calculator of 1975 whose keys you press with the mouse.
- Cut and paste: the run `gypsy` is the editor of 1975 where they took the form of today, by Larry Tesler and Timothy Mott. It runs on the Alto I, on a pack that
  `./fetch-resources.sh` builds from its files in the second archive of the Computer History Museum, as no image of its own is known. It prints, too, on the
  HyType daisy-wheel printer plugged into its Alto: Printer and then Start, and the sheet shows in the card of the Alto.
- Fonts: in the run `fred` you draw a letter with curves in FRED, PrePress turns it into dots and Bravo writes with it. Its help goes step by step, and
  `./fetch-resources.sh` builds its pack from the programs in the archive of the Computer History Museum.
- Drawings: `jam` is JaM, the language that PostScript comes from: you type a line and it draws. `griffin` makes illustrations of lines, curves and filled areas, and
  has eight of PARC to open. `./fetch-resources.sh` builds the pack of each from its files in the second archive of the Computer History Museum.
- Links: in `poppy`, a program of 1978, you click a term in bold to jump to where it is defined, in the same document or in another, Back returns, and you can add a
  link of your own. `./fetch-resources.sh` builds its pack from the files in the same archive. In the room `network-poppy` the same documents are on
  Ivy, a file server, as in 1978, and a link that Alan adds shows for Adele.
- Bravo and Draw have each one a run too, `bravo` and `draw`, with a help to learn them.
- More programs with a run each: `markup` paints, with what was almost certainly the first pop-up menu; `sil` draws circuits and `icarus` chips, and their
  help makes an adder and a transistor step by step; `neptune` copies and deletes files.
- The tests of Xerox: `dmt` tests the memory, `madtest` the microcode and the arithmetic, and `crttest` shows the grids that adjusted the screen.
- More games and graphics: the runs `games`, `gamesb`, `clark-games` and `netboot-games` start each one with a command.
  Pinball, in `pinball`, `games`, `gamesb`, `netboot-games` and `alto-boots`, sounds through the loudspeaker plugged into the Alto of the run.

## Rooms

A room is a JSON file in `resources/rooms/` that says all of each of its Altos, with the keys
of a run file, so it needs no other file. All of them run at once; a click or a tap on one gives it the keyboard, the mouse and the sound.

| Room | Altos | Cable |
|---|---|---|
| `smalltalks` | Smalltalk-72, Smalltalk-76 and Smalltalk-80 | no |
| `two-stations` | One Alto fetches a file from another with Ftp | yes |
| `time-server` | An Alto learns the time and its network number from the Mesa Gateway | yes |
| `network-names` | Ftp opens a connection by the other Alto's name, which the Mesa Gateway looks up | yes |
| `network-netexec` | NetExec loads programs that the Mesa Gateway serves over the cable, not from the Alto's disk | yes |
| `network-maze-war` | Maze War for two | yes |
| `network-etherwatch` | Two Altos play Maze War, and a third one, a silent observer, watches their packets with EtherWatch | yes |
| `network-trek` | Trek for two | yes |
| `network-battleship` | BattleShip for two, in turns | yes |
| `network-chess` | Chess for two people: each move shows on both boards | yes |
| `network-go` | Go for two people, on a board of nine by nine | yes |
| `network-chat` | Two Altos in conversation with Chat | yes |
| `network-teleswat` | Swat, the debugger, on one Alto debugs the other | yes |
| `network-print` | An Alto sends a memo to the print server, whose Dover prints it | yes |
| `network-bravo-print` | You write a line in Bravo and print the document on the Dover | yes |
| `network-mail` | Alan writes to Adele with Laurel, through an IFS file server. Make its disk first, once: `./fetch-resources.sh` and then `./build-ivy-pack.sh` | yes |
| `network-poppy` | Alan and Adele read with Poppy the documents of an IFS file server, and share a link. Make the server's disk first, once, as for `network-mail`; if you made it before it had these documents, run `./build-ivy-pack.sh` again | yes |
| `network-smalltalk-ftp` | Smalltalk-76 fetches a picture from another Alto and shows it | yes |

## Emulated hardware

- Alto I and Alto II XM: CPU, microcode PROMs (with the dispatch PROM) and control RAM of 1K or 3K
- Main memory: one bank on the Alto I, 256 KW in four 64 KW banks on the Alto II XM
- Two Diablo 31 or 44 drives
- Display, cursor, keyboard, mouse and keyset
- Audio DAC at 177776B (the Smalltalk-72 Music System)
- Ethernet controller, word by word at the cable's rate: an in-process `EthernetHub`, a timed cable stepped once per
  microcycle, with carrier, deferral and collisions the microcode backs off from; ContrAlto's UDP encapsulation
  carries whole packets, without collisions. The Altos of a room share an `EthernetHub`, on the web and on iOS.
  Between computers, `./alto-run.sh` plugs a run's Alto into ContrAlto 2's UDP cable (broadcasts on port 42424) and
  the iOS app into a cable of unicast links to the other Interims on its local network, found by Bonjour (see
  [iOS/README.md](iOS/README.md), Ethernet); the web has no cable between computers, as a browser has no UDP
- Trident board with eight T-80 or T-300 drives, for a run that names a Trident pack, an image or a blank one
- Orbit board and Dover laser printer, for a run with `"printer": "dover"`
- Utility port: the 16 output signals of UTILOUT at 177016B. A run, or a machine of a room, with `"utilityPort": "loudspeaker"`
  has a loudspeaker plugged into it, as Pinball, Chat and Laurel expect; it is a device outside the Alto, and without the key nothing is plugged in.
  With `"utilityPort": "hytype"` it has the Diablo HyType daisy-wheel printer, the one Gypsy prints on: its sheets show in the card of the Alto, as the Dover's do
- Power: a run, or a machine of a room, with `"power": "auto+button"`, the default, starts by itself and can be powered off and on;
  `"auto"` starts by itself and has no button, and `"button"` stays off until its button is pressed

The lobby draws on each demo what it has: Ready to use (a prepared snapshot), its topics (Smalltalk, Games, Demos, Office, Network, Programming, Tests and System), Sound and Printer.

A run that names no Trident pack or no printer is an Alto without that board.

## Design

- The emulator core is deterministic, platform-free C++, written in the subset Babel converts to Java.
- Each platform supplies a thin host behind small pure interfaces (display, input, storage, timer, audio) and drives the emulation loop.
- Test-driven, in small steps, with the simplest design that works.

## Layout

| Folder | What |
|---|---|
| `cpp/Interim` | The core, which Babel converts |
| [`cpp/InterimShared`](cpp/InterimShared/README.md) | The runs every host and the Java SDK share: the run file, its JSON and the run lists, which Babel converts too |
| [`cpp/InterimPlatform`](cpp/InterimPlatform/README.md) | File Adapters and platform code the hosts and tests share |
| [`cpp/InterimHost`](cpp/InterimHost/README.md) | Native C++ every host shares: sessions, rooms, input pacing, activity, panel layout |
| [`cpp/InterimTests`](cpp/InterimTests/README.md) | doctest unit and acceptance tests, from the command line or Xcode |
| `cpp/InterimTools` | Native tools (`dsk-ls`, `alto-run`, `room-operator`) |
| [`Emscripten`](Emscripten/README.md) | The web host |
| [`iOS`](iOS/README.md) | The iPad and iPhone app |
| `java/InterimSDK` | The core and the shared runs converted to Java by Babel (`com.consultar.interim`, `com.consultar.interim.shared`) |
| `java/InterimBabel` | The Babel conversion for Interim |
| [`resources`](resources/README.md) | The run and room files every host reads; and the ROMs, disks and archives, fetched locally, never in git |
| `tools` | Download, run-list and bundling scripts, and the tests of every script |

## Hosts

- **Web** ([Emscripten/README.md](Emscripten/README.md)): the core in WebAssembly drawing on a canvas. The Interim Alto Lobby at
  the site's root shows as cards the rooms and then the runs of the Highlights, with a button for All and one for each icon, and a search that also looks in the commands;
  `room.html?room=...` boots a room or a run, which is a room of one Alto, shows a splash until the first frame, and has a
  panel with its help and a card for each Alto with its speed, the activity of its hardware, a list of its
  `commands` with a ▶ button that types the chosen one, its drives and the sheets of its printer. Each Alto runs in a Web Worker of its own and those on the cable together in
  one. On a touch screen a finger moves the mouse, and the page shows its three buttons. A run is a JSON file in
  `resources/runs/` naming the system (Alto I or Alto II XM), the control RAM, the packs, the
  printer and the background, a color or an image, around the Alto's screen.
- **iPad and iPhone** ([iOS/README.md](iOS/README.md)): one UIKit app, `iOS/Interim.xcodeproj`, that lists the same
  rooms and runs and bundles their packs locally, with edge panels for the Alto keyboard, the keyset, the mouse buttons
  the room's info and printed pages and a card for each Alto, a hardware keyboard, a USB or Bluetooth mouse or touch, and landscape on iPad
  and iPhone.
- **InterimHost** ([cpp/InterimHost/README.md](cpp/InterimHost/README.md)): the portable C++ both hosts share, tested
  with the rest.
- **Java**: only the SDK for now. `./convert.sh` regenerates `java/InterimSDK` from the core and the shared runs and `./java-compile.sh`
  compiles it; there is no Java host yet.

## Disk images, ROMs and documents

None are in git (see [resources/README.md](resources/README.md)), nor are the [pictures](#pictures-you-will-not-have).

- `./fetch-resources.sh` downloads the PROMs, the disk packs, the microcode sources and the CHM and bitsavers archives
  into `resources/` from pinned commits and URLs, and checks every file against `resources/MANIFEST.sha256`.
- `./build-ivy-pack.sh`, after it, builds the one disk that no archive has, that of the server Ivy, which the rooms
  `network-mail` and `network-poppy` use (see [Tools](#tools)). Run it once, if you want those rooms: it takes from 10 to
  20 minutes. To a pack made before it had the documents of `network-poppy` it adds only them, in about 5 minutes.
- `tools/fetch-preservation.sh [group...]` downloads the Alto material kept for preservation (Smalltalk software,
  schematics and manuals, magazines) into `resources/restricted/preservation/<group>/`, resuming partial downloads and
  checking size, SHA-1 and MD5. With no group it fetches every group in `tools/preservation-files`.

## Build and test

Run from the repository root:

| Script | What |
|---|---|
| `./test.sh [debug\|release]` | Builds and runs the C++ unit tests in parallel (debug by default, with sanitizers), not the acceptance tests |
| `./test-acceptance.sh [release\|debug]` | Builds and runs the C++ acceptance tests in parallel, on the real ROMs and disks (release by default) |
| `./verify.sh` | Runs all the tests of the scripts (`tools/tests/*-test.sh`, naming the failing ones at the end), then every C++ test, unit and acceptance, in debug and release, then converts, format-checks and compiles the Java SDK and fails if the committed SDK is stale |
| `./benchmark.sh` | Boots xmsmall.dsk for 60M microcycles in release and prints the speed |
| `./build-wasm.sh MODE=release` | Builds the web page into `build/InterimEmscripten/release/app/` |
| `./test-wasm.sh [release\|debug]` | Builds and runs the web host's unit and browser tests |
| `./serve-wasm.sh [release\|debug] [port]` | Serves the page at `http://127.0.0.1:8000/` with the local `resources/restricted`; the browser asks for each file before it uses its copy (`Cache-Control: no-cache`), so a reload shows the last build |
| `./convert.sh` | Converts the core to Java with Babel and formats it |
| `./java-compile.sh` | Compiles the Java SDK with `-Xlint:all -Werror` |
| `./update-java-sdk.sh` | When the core has no uncommitted changes, converts it to Java with Babel, compiles it, commits the Java SDK if it changed and pushes |
| `./format-java.sh [--check]` | Formats the handwritten Java with the project's Eclipse formatter |
| `./apply-patches.sh tmp/<name>.mbox` | Applies an mbox, runs the tools tests and only the other checks that what it is about to push needs, and pushes; when a check fails, the branch goes back to where it was; the Java SDK follows apart, with `./update-java-sdk.sh`. When the resulting tree is one that already passed every check on this computer (recorded in `~/.cache/interim/verified-trees`, unless something missing here skipped a test), it only builds the wasm and pushes |
| `./clean.sh` | Removes `build/` |

Environment variables:

- `CONTAINER_RUNTIME=docker` (or `podman`): the wasm build runs in the emscripten/emsdk image and the browser tests in
  the image of `Emscripten/test/runner/Dockerfile`; without it they need `em++`, clang++ with libc++, Chrome and
  chromedriver locally. With it, the test that reads a printed PDF back with poppler's `pdfimages` runs it in an image of
  its own (`tools/pdfimages-in-container/`) when this computer has none. `apply-patches.sh` uses docker by default.
- `INTERIM_RESOURCES`: where the tests and `serve-wasm.sh` find `resources/` (by default the checkout's).
- `INTERIM_LONG_TESTS=1`: also runs the long acceptance tests (MADTEST, BFSTest, OrbitTest, the Mesa Gateway,
  printing, some of the rooms...).
- `INTERIM_WARNINGS_STOP_THE_BUILD=yes`: a warning of the C++ compiler stops the build. `apply-patches.sh` sets it for its
  checks; what is already compiled is not compiled again for it.
- `INTERIM_CONCURRENT_CHECKS`: how many browser checks run at once (one a core by default).
- `BABEL_HOME` and `BROWNIELIBS_HOME`: Babel and the Java formatter, by default next to the checkout.

Tests that need the ROMs or disks are skipped, with a message, when `resources/` lacks them.

## Tools

- `./dsk-ls.sh pack.dsk` lists the files of an Alto Diablo pack image in SysDir's order, one per line, for scripts:
  `name,bytes,created,written`, e.g. `aclock.run,12622,1916-02-10T16:09:23Z,1988-02-15T16:22:13Z` (the times from
  the leader page, ISO 8601 in UTC, as the Alto counts them from 1901 in GMT; an Alto whose clock was never set
  counts from 0 at boot, hence the times early in 1901; empty when never set; Alto file names hold only letters,
  digits and `+-.!$`, never a comma). It builds the native tool (`cpp/InterimTools`) when needed.
- `./alto-run.sh run.json seconds [interface] [host address]` runs the Alto of a run file with no screen, at real time, for the seconds
  given, on the Ethernet host address given in octal or else the run's (an empty interface, `""`, is the first that broadcasts), its PROMs and packs, Diablo and Trident, from the restricted resources (`INTERIM_RESOURCES`), and says how many cycles it ran or
  where it halted, and a line for each sheet its Dover prints (`printed sheet 1`), which it does not keep. A run with `"ethernet": "udp"` is plugged into ContrAlto 2's UDP cable: the Alto's packets go out as
  broadcasts on port 42424 of the interface's subnet (the one named, or the first that is up and broadcasts) and the
  packets of the other stations on it come in, a line for each: `sent to 0 from 101, type 1000, 13 words`.
  A packet this machine cannot send, as when its network is down, is lost, as on a cable, and the Alto goes on: a second
  line says `lost: could not send it to 192.168.1.255`. Only one station per machine
  can bind port 42424, and ContrAlto drops what comes from its own IP, so a ContrAlto to talk to runs on another
  machine. Give each Alto on the cable its own `hostAddress`.
- `./build-ivy-pack.sh` builds `disks/trident/ivy.dsk300` in the restricted resources, the pack of the IFS file and mail
  server of the rooms `network-mail` and `network-poppy`: the original TFU and IFS make it from a blank T-300 on emulated Altos with no
  screen, typed at by the scripts of `tools/ivy-pack/`. No archive has this pack, and without it the rooms do not
  start. Run it once, after `./fetch-resources.sh`; it takes from 10 to 20 minutes, depending on the computer. Run again, it
  leaves a complete pack as it is, and adds the documents of Poppy, in about 5 minutes, to one that lacks them. To make the
  pack again from nothing, delete it first.
- `build/InterimTools/room-operator restricted/ room.json script [snapshot]`, built by `make -C cpp/InterimTools`,
  runs a room with no screen, as fast as the computer can, while a script works at it, a step on each line:
  `run 60000000` cycles, `type 0 Trek/B\r` at the first Alto, `save 0 file`, its Trident pack, or `snapshot file`, the
  whole room as it is at that moment, its packs included. Given that file as `snapshot`, the room it carries goes
  on from there, whatever `room.json` says today. Both files are in the restricted resources: like the packs, they hold Xerox software. Give a
  snapshot made again a new name: a web server may let browsers keep the old file, as genesis does for a day.
- `tools/fetch-preservation.sh`: see [Disk images, ROMs and documents](#disk-images-roms-and-documents).
- `tools/list-runs.sh runs/` prints the run or room files of a folder as a JSON list, the web lobby's
  `runs/index.json` and `rooms/index.json`.
- `tools/bundle-runs.sh runs/ restricted/ bundle/ rooms/ backgrounds/ help/ style.css screenshots/` copies the runs, the rooms and the packs,
  screenshots, snapshots and background images the runs and the rooms name into the iOS app's bundle.

## References

In order of authority, when they disagree:

1. The original ROMs and PROMs, and the original disk packs with their software and diagnostics:
   [bitsavers Alto firmware and disk images](http://www.bitsavers.org/bits/Xerox/Alto/),
   [CHM Xerox Alto file system archive](https://xeroxalto.computerhistory.org/),
   [CHM Xerox PARC file system archive](https://xeroxparcarchive.computerhistory.org/),
   [alto_files](https://github.com/hsnaves/alto_files) (a mirror of both).
2. The original documentation: the Alto Hardware Manual, schematics and microcode sources
   ([bitsavers Alto documentation](http://www.bitsavers.org/pdf/xerox/alto/)).
3. Other emulators, none above the others:
   - [ContrAlto 2](https://github.com/jdersch/Contralto2) by Josh Dersch (BSD-3-Clause), the cycle-exact regression oracle
   - SALTO, the simulator built from the PROMs and schematics (in alto_files, `bitsavers/simulator/salto`; GPL, read only)
   - [MAME alto2](https://github.com/mamedev/mame/tree/master/src/devices/cpu/alto2), derived from SALTO

## License

MIT. See [LICENSE](LICENSE).
