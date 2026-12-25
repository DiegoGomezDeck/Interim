# Interim

A Xerox Alto emulator that aims to run all Alto software and every Smalltalk from 72 to 80, in the browser, on the iPad and
on the iPhone. It is named in honour of Alan Kay, who called the Alto the "interim Dynabook".

| ![The windows of Smalltalk-76](resources/screenshots/smalltalk-76-xmsmall.png) | ![A drawing of three Altos in Griffin, with its menu open](resources/screenshots/griffin.png) | ![The table of Pinball](resources/screenshots/pinball.png) |
|---|---|---|
| Smalltalk-76, windows and a class browser | Griffin, an illustration program | Pinball, with its sound |

The Alto was built at Xerox PARC from 1973 on. Interim runs its original microcode and its original disks, cycle by cycle: Smalltalk,
editors with fonts and with cut and paste, drawing programs, laser printing, mail and games, and several Altos at once
on one Ethernet cable.

## Demos

Six to start with. Each one has a help that says step by step what to do and what you will see:

- **`xmsmall`**: Smalltalk-76, with what Steve Jobs saw of it at PARC in 1979.
- **`smalltalks`**: Smalltalk-72, 76 and 80 side by side, on three Altos.
- **`gypsy`**: the editor of 1975 where cut and paste took the form of today.
- **`network-bravo-print`**: write in Bravo, and print the page on a Dover laser printer over the network.
- **`network-maze-war`**: Maze War for two, on an Ethernet cable.
- **`pinball`**: a pinball table of 1978, with its sound.

[All the demos](docs/demos.md): about a hundred runs and 18 rooms of several Altos.

## Get started

The repository has no ROMs and no disks, as they are Xerox's: a fresh clone builds, but has nothing to boot until step 1. You need:

| | To download the disks and run the tests | To build the web page |
|---|---|---|
| **macOS** | The Xcode command line tools | Docker |
| **Linux** (Ubuntu) | `sudo apt install git curl unzip make clang libc++-dev libc++abi-dev libclang-rt-dev zlib1g-dev` | Docker |

The iPad and iPhone app needs a Mac with Xcode. Run from the repository root, in this order:

1. `./fetch-resources.sh` downloads the PROMs and the disk packs and builds the packs that no site has whole. It needs a few GB of disk.
2. `./build-ivy-pack.sh`, only for the rooms of the server Ivy, `network-mail` and `network-poppy`: it makes the pack of that server from the
   disks of step 1, in 10 to 20 minutes. Every other room and run works without it.
3. Then the web page, the iPad and iPhone app, or both:
   - **Web:** `CONTAINER_RUNTIME=docker ./build-wasm.sh MODE=release` (without the variable it needs `em++`), then
     `./serve-wasm.sh`, which needs Python 3, and open `http://127.0.0.1:8000/`. A pack built while it serves needs
     it started again.
   - **iPad and iPhone:** open `iOS/Interim.xcodeproj` in Xcode, choose a simulator or a device and Run (for a device,
     name your team first: see [iOS/README.md](iOS/README.md), Build). The app bundles the packs as it is built, so
     build it again after steps 1 or 2.
4. Choose a run or a room, and follow its help.

## What it emulates

The Alto I and the Alto II XM, with their microcode PROMs and control RAM, Diablo and Trident disks, display, keyboard, mouse and keyset,
sound, Ethernet, the Dover laser printer and the HyType daisy-wheel printer. It passes the Xerox diagnostics DMT, MADTEST, DiEx,
BFSTest, TriEx (Trident) and OrbitTest. The [reference](docs/reference.md) has the details, the command line tools and the sources
Interim is checked against.

One core in C++ serves every target: native, WebAssembly and Java. The Java SDK in `java/InterimSDK` is converted from the core with Babel, a
C++ to Java converter that is not part of this repository. Nothing else needs it: neither the web page, nor the app, nor
the C++ tests.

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
| `docs` | The [demos](docs/demos.md), the [reference](docs/reference.md) and how to [maintain](docs/maintaining.md) Interim |
| `tools` | Download, run-list and bundling scripts, and the tests of every script |

## Build and test

| Script | What |
|---|---|
| `./test.sh [debug\|release]` | Builds and runs the C++ unit tests in parallel (debug by default, with sanitizers), not the acceptance tests |
| `./test-acceptance.sh [release\|debug]` | Builds and runs the C++ acceptance tests in parallel, on the real ROMs and disks (release by default) |
| `./test-wasm.sh [release\|debug]` | Builds and runs the web host's unit and browser tests |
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
[screenshots](resources/screenshots/README.md) and some [background images](resources/backgrounds/README.md), which show the work of others. Interim is not
affiliated with Xerox, PARC, SRI International or the Computer History Museum.
