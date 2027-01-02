# Interim

A Xerox Alto emulator that aims to run all Alto software and every Smalltalk from 72 to 80, in the browser, on the iPad and
the iPhone, and in a Java window on the desktop. It is named in honour of Alan Kay, who called the Alto the "interim Dynabook".

![An office of six Altos at work, with its disks and printers; then five programs on the screen of the Alto: Smalltalk-76 draws a dragon curve over its windows, a ball runs in Pinball, Griffin paints three Altos joined by a ring, a player of Maze War shoots another, and Pygmalion works out a factorial with icons; and the Encyclopedia, with the stories of the programs and of the people who made them](docs/interim.gif)

The Alto was built at Xerox PARC from 1973 on. Interim runs its original microcode and its original disks, cycle by cycle: Smalltalk,
editors with fonts and with cut and paste, drawing programs, laser printing, mail and games, and several Altos at once
on one Ethernet cable.

One of the goals of Interim is to bring back the whole experience of using an Alto, or several of them together, not only their programs. That is why it
emulates the machine as closely as we can, puts several Altos in a room with their cable and their printers, and has a model to scale of the
[Alto in 3D](https://diegogomezdeck.github.io/Interim/alto-3d/). Now we are recovering the noises that its disks and printers made. [All the parts of that goal](GOALS.md).

## Demos

Six to start with. Each one has a help that says step by step what to do and what you will see:

- **`xmsmall`**: Smalltalk-76, with what Steve Jobs saw of it at PARC in 1979.
- **`smalltalks`**: Smalltalk-72, 74, 76 and 80 side by side, on four Altos.
- **`gypsy`**: the editor of 1975 where cut and paste took the form of today.
- **`network-bravo-print`**: write in Bravo, and print the page on a Dover laser printer over the network.
- **`network-maze-war`**: Maze War for two, on an Ethernet cable.
- **`pinball`**: a pinball table of 1978, with its sound.

One more runs on the web with nothing to install: the **[prime sieve](https://diegogomezdeck.github.io/Interim/prime-sieve/)**, where an Alto with no disk finds the primes below 1,000,000 in the memory that its screen shows.
It has nothing of Xerox's inside: its [microcode](microcode/sieve/README.md) is our own.

[All the demos](docs/demos.md): the runs, of one Alto, and the rooms, of several.

Many of these programs had no disk that started. [`recoveries`](recoveries/README.md) has the recipes that put them back together, for Interim and for other emulators.

## The Alto in 3D

[![The Alto II in 3D: closed, and open with its disk drive and its card cage drawn out](models/alto-ii.png)](https://diegogomezdeck.github.io/Interim/alto-3d/)

**[Turn it in your browser](https://diegogomezdeck.github.io/Interim/alto-3d/)**, on a computer or a phone, with nothing to install. It is a model to scale of a real Alto II, outside and inside.
[`models`](models/README.md) has its Blender files, the program that builds them, and where each measure comes from.

[`sounds`](sounds/README.md) has how it sounded: its fans, its disk drive and its printer, one by one.

## Get started

Interim runs on three platforms, with the same demos. Choose one, or more:

| | [Web](#run-it-on-the-web) | [iPad and iPhone](#run-it-on-an-ipad-or-an-iphone) | [Java desktop](#run-it-in-java) |
|---|---|---|---|
| **What it is** | A page that your own computer serves to its browser | An app that you build and install with Xcode | A window of its own on your computer |
| **You build it on** | macOS or Linux | macOS | macOS or Linux |
| **You need** | Docker and Python 3 | Xcode 26 or later and, for a real device, an Apple Account; a free one is enough | A JDK 21 or later |
| **Keyboard and mouse** | Those of the computer | An Alto keyboard on the screen and your fingers, or a keyboard and a mouse plugged in | Those of the computer |
| **Room on the disk** | About 7 GB, half of it Docker's image of the compiler | About 3 GB, besides Xcode and its simulators | About 2 GB, besides the JDK |
| **The Alto's disks** | Read from `resources/` as each demo opens | Copied inside the app as it is built | Read from `resources/` as each demo opens |
| **Altos on other devices** | No: a room has its cable inside the page | Yes: the run `cable-diag` is on one cable with the other iPads and iPhones of the same Wi-Fi | No: a room has its cable inside the program |

### First, the Alto's disks

All three need them. The repository has no Alto ROMs and no disks, as they are Xerox's: a script downloads them to your computer.

1. Install the tools:
   - **macOS:** `xcode-select --install`, unless you have Xcode.
   - **Ubuntu:** `sudo apt install git curl unzip make clang libc++-dev libc++abi-dev libclang-rt-dev zlib1g-dev patch perl python3`
2. Get this repository, `git clone https://github.com/DiegoGomezDeck/Interim.git`, and in its folder, `cd Interim`, run `./fetch-resources.sh`. It downloads the PROMs and the disk packs, checks each one, and builds the packs that no site
   has whole. They take about 2 GB and a few minutes. When all is well it says how many files it verified, and then what it downloaded and changed; when a site does not answer, run it again.
   The messages `fs: check_disk_descriptor: DiskDescriptor. not found` on the way are normal.

**To try only one demo** on the web, with [Docker](https://docs.docker.com/get-started/get-docker/) started, run `./run-web.sh pinball` instead: it gets the PROMs and the disk of Pinball, about 3 MB, builds the page and
serves it at `http://127.0.0.1:8000/`. For the iPad and iPhone, `./fetch-resources.sh pinball` gets the same files and Xcode builds the app with them. The other cards of the Lobby stay there without their disks. In Java, after the same script, `./run-java-desktop.sh pinball` opens it.
`./fetch-resources.sh list` shows the demos, and which of them can be fetched alone: more than half. The rest need disks that are built from whole archives or on an emulated Alto, and come with `./fetch-resources.sh`.

The whole download is enough for nearly every demo. Eleven more disks are on no site, and an emulated Alto makes them on your computer: they are for the mail and file server Ivy, the file server Indigo, TeX,
Mockingbird, Straw, Beads, SHAZAM, Poplar, BOUNCE, TeleSil and our own WOPR. `./build-packs.sh` makes those you lack, in one to two hours, now or any other day. A demo without its disk says which
script makes only that one.

### Run it on the web

1. Install [Docker](https://docs.docker.com/get-started/get-docker/) and start it.
   On Linux, also [let your user run Docker without `sudo`](https://docs.docker.com/engine/install/linux-postinstall/), and log out and in again.
2. Run `./run-web.sh`, and leave that terminal open; Control-C ends it. It downloads what is missing, builds the page and serves it. The first time it takes a few minutes more, as Docker downloads the compiler, about 850 MB.
3. Open `http://127.0.0.1:8000/` in Chrome, Safari or Firefox, on the same computer. You see the Interim Alto Lobby, a page of cards with the rooms and the runs.

If another program has the port 8000, `./run-web.sh 8001` uses 8001. `./serve-wasm.sh` serves again the page you already built.

### Run it on an iPad or an iPhone

The app is not in the App Store: it carries the Alto's disks inside, so each one builds their own and must not distribute it. It needs iOS or iPadOS 17 or later.

Xcode comes without iOS. If it shows a Get button at the top of the window as you open the project, press it and wait for the download, of several GB.

**In the simulator**, with no Apple Account:

1. Open `iOS/Interim.xcodeproj` in Xcode.
2. Choose an iPad or an iPhone simulator at the top of the window, and Product > Run (⌘R).
3. The app opens on the Interim Alto Lobby, the same cards as on the web.

**On your own iPad or iPhone**, with a free Apple Account:

1. In Xcode, Settings > Accounts, add your Apple Account. It gives you a team with your name and "(Personal Team)".
2. Select the project Interim, the target Interim and its tab Signing & Capabilities. In Team choose yours, and change Bundle Identifier to
   one that nobody else uses, such as `com.yourname.interim`, as Apple lets only one team use each identifier. Both changes are for your computer only: leave them out of your commits.
3. Connect the device with a cable, unlock it and trust the computer. Choose it at the top of the window.
4. On the device, turn on Settings > Privacy & Security > Developer Mode, and let it restart.
   The switch shows only once the device has been connected to Xcode.
5. Product > Run (⌘R). If the device says that the developer is not trusted, trust yourself in Settings > General > VPN & Device Management, and run it again.

With a free account the app stops opening after 7 days: run it from Xcode again. Build it again too after you download or make more disks.

### Run it in Java

1. Install a JDK 21 or later, with `java` and `javac` on the PATH.
2. Run `./run-java-desktop.sh`. It compiles the program and opens the Interim Alto Lobby, with the demos whose disks you have. The Encyclopedia is not in it.

Given a name, it opens that run or room, `./run-java-desktop.sh pinball`; given a file, a disk pack, `./run-java-desktop.sh path/to/pack.dsk`, or a snapshot, `./run-java-desktop.sh path/to/name.snapshot`.

### Update it

After `git pull`, run `./run-web.sh` again. For the iPad and iPhone, run `./fetch-resources.sh` and then the app from Xcode; for Java, the same script and then `./run-java-desktop.sh`. All keep the disks you made.

### Your first demo

In the Lobby choose **Pinball**. The Alto starts from its disk and, in a few seconds, shows the Executive, where you type commands. The help has the command to type, `Pinball`, what you will see, and the keys of the game. Using Interim, below the help, says which key of today is each key of the Alto and how to press the three buttons of its mouse.
The help is on the right; where it does not show, the round button at the bottom right opens it.

## Ports by others

Each one lives in its own repository, and its author looks after it:

- [Interim.app](https://github.com/probonopd/Interim.app), by Simon Peter: a native app for the Gershwin desktop, made with GNUstep. The Alto stands on a desk, with its keyboard, keyset, mouse and disk drive.

## What it emulates

The Alto I and the Alto II XM, with their microcode PROMs and control RAM, Diablo and Trident disks, display, keyboard, mouse and keyset,
sound, Ethernet, the Dover laser printer and the HyType daisy-wheel printer. It passes the Xerox diagnostics DMT, MADTEST, DiEx,
BFSTest, TriEx (Trident) and OrbitTest. The [reference](docs/reference.md) has the details, the command line tools and the sources
Interim is checked against.

One core in C++ serves every target: native, WebAssembly and Java. The Java SDK in `java/InterimSDK` is converted from the core with Babel, a
C++ to Java converter that is not part of this repository. Nothing else needs it: neither the web page, nor the app, nor
the C++ tests, nor the Java desktop, which compiles the Java SDK as it is committed.

## Layout

| Folder | What |
|---|---|
| `cpp/Interim` | The core, which Babel converts |
| [`cpp/InterimShared`](cpp/InterimShared/README.md) | The runs every host and the Java SDK share: the run file, its JSON and the run lists, which Babel converts too |
| [`cpp/InterimPlatform`](cpp/InterimPlatform/README.md) | File Adapters and platform code the hosts and tests share |
| [`cpp/InterimHost`](cpp/InterimHost/README.md) | Native C++ every host shares: sessions, rooms, input pacing, activity, panel layout; Babel converts most of it |
| [`cpp/InterimTests`](cpp/InterimTests/README.md) | doctest unit and acceptance tests, from the command line or Xcode |
| `cpp/InterimTools` | Native tools (`dsk-ls`, `assemble-microcode`, `alto-run`, `room-operator`, `splash-picture`, `icon-pictures`) |
| [`Emscripten`](Emscripten/README.md) | The web host |
| [`iOS`](iOS/README.md) | The iPad and iPhone app |
| `java/InterimSDK` | The core, the shared runs and the host code converted to Java by Babel (`com.consultar.interim`, its `shared`, its `host` and the snapshots of its `platform`) |
| `java/InterimJavaDesktop` | The Java desktop: a window in Swing on the Java SDK, with the Lobby, the rooms, their sound, the printed sheets and the snapshots, and its JUnit tests |
| `java/InterimBabel` | The Babel conversion for Interim |
| [`microcode/sieve`](microcode/sieve/README.md) | Microcode of our own for the Alto II: the sieve of Eratosthenes, with no disk and no Xerox software |
| [`microcode/pi`](microcode/pi/README.md) | The same, for 2,035 decimals of pi |
| [`bcpl/wopr`](bcpl/wopr/README.md) | A program of our own for the Alto, in BCPL: it teaches itself tic-tac-toe |
| [`resources`](resources/README.md) | The run and room files every host reads; the PROM images of our own microcode; and the ROMs, disks and archives, fetched locally, never in git |
| [`recoveries`](recoveries/README.md) | The recipes that bring software of Xerox PARC back to life, for any emulator. They use nothing outside their folder |
| [`models`](models/README.md) | The Alto II in 3D, outside and inside, and its printers, the HyType and the Dover, to scale, and the program that builds them. [Turn it in your browser](https://diegogomezdeck.github.io/Interim/alto-3d/) |
| [`sounds`](sounds/README.md) | The sound of the Alto's fans, of its Diablo drive, of the HyType and of the Dover, one file for each, and the program that synthesizes them |
| `docs` | The [demos](docs/demos.md), the [reference](docs/reference.md), how to [port](docs/porting.md) Interim and how to [maintain](docs/maintaining.md) it |
| `tools` | Download, run-list and bundling scripts, and the tests of every script |

## Build and test

| Script | What |
|---|---|
| `./test.sh [debug\|release]` | Builds and runs the C++ unit tests in parallel (debug by default, with sanitizers), not the acceptance tests |
| `./test-acceptance.sh [release\|debug]` | Builds and runs the C++ acceptance tests in parallel, on the real ROMs and disks (release by default) |
| `./test-wasm.sh [release\|debug]` | Builds and runs the web host's unit and browser tests |
| `./test-ios.sh [whole]` | On a Mac with Xcode, builds the iPad and iPhone app and runs its tests on the simulator of an iPad, and on that of an iPhone only those that depend on the device (all with `whole`) |
| `./test-recoveries.sh` | Runs the tests of the recipes in `recoveries/`, which download what each one needs (needs Python 3, with Pillow and NumPy for those that make pictures) |
| `./test-models.sh` | Runs the tests of the program that builds the models in 3D (needs Python 3.13; downloads Blender's library for Python the first time) |
| `./test-sounds.sh` | Runs the tests of the program that makes the sounds of the hardware (needs Python 3.13; downloads NumPy and PyAV the first time) |
| `./test-java-desktop.sh` | Compiles the Java SDK, the Java desktop and its tests, and runs them with JUnit, with no window. The first time it downloads JUnit's console launcher 1.13.4 from Maven Central (`repo1.maven.org`), checks its SHA-256 and keeps it in `resources/.cache/java/` |
| `./run-web.sh [demo] [port]` | Downloads what is missing, or only one demo, builds the web page and serves it |
| `./run-java-desktop.sh [run, room, pack.dsk or file.snapshot]` | Compiles the Java SDK and the Java desktop and opens its window: the Lobby, or the run, the room, the disk pack or the snapshot it is given |
| `./build-packs.sh` | Makes, on an emulated Alto, the disks that no site has and that you lack |
| `./build-wasm.sh MODE=release` | Builds the web page into `build/InterimEmscripten/release/app/` |
| `./serve-wasm.sh [release\|debug] [port]` | Serves the page at `http://127.0.0.1:8000/` with the local `resources/restricted`; the browser asks for each file before it uses its copy (`Cache-Control: no-cache`), so a reload shows the last build |
| `./benchmark.sh` | Boots xmsmall.dsk for 60M microcycles in release and prints the speed |
| `./clean.sh` | Removes `build/` |

Tests that need the ROMs or disks are skipped, with a message, when `resources/` lacks them.

## Contribute

Pull requests are welcome: read [CONTRIBUTING.md](CONTRIBUTING.md) first. The scripts and variables for whoever maintains Interim are in
[docs/maintaining.md](docs/maintaining.md).

## License

Interim's own code, tools and texts are MIT: see [LICENSE](LICENSE). What comes from others is in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

The license does not cover the Alto's ROMs, disks and documents, which the scripts download from the sites that keep them, nor the
[screenshots](resources/screenshots/README.md), some [background images](resources/backgrounds/README.md) and the pictures of the [Encyclopedia](resources/help/README.md#the-encyclopedia), which show the work of others. Interim is not
affiliated with Xerox, PARC, SRI International or the Computer History Museum.
