# Reference

What Interim emulates, the hosts it runs on, its disks and its tools, in detail.

- [Emulated hardware](#emulated-hardware)
- [Design](#design)
- [Hosts](#hosts)
- [Disk images, ROMs and documents](#disk-images-roms-and-documents)
- [Tools](#tools)
- [Sources](#sources)

## Emulated hardware

- Alto I and Alto II XM: CPU, microcode PROMs (with the dispatch PROM) and control RAM of 1K or 3K
- Main memory: one bank on the Alto I, 256 KW in four 64 KW banks on the Alto II XM
- Two Diablo 31 or 44 drives
- Display, cursor, keyboard, mouse and keyset
- Audio DAC at 177776B (the Smalltalk-72 Music System), a device that is put on the Alto or not: a run, or a machine of a room, with `"playsAudioDAC": true` has one,
  and without the key what a program stores there is not heard
- Ethernet controller, word by word at the cable's rate: an in-process `EthernetHub`, a timed cable that takes 1000 microcycles
  (0.17 ms) to carry a signal, so its Altos take turns of as many, with carrier, deferral and collisions the microcode backs off from. What a collision cuts reaches the others as a
  packet with a bad CRC or incomplete. Each Alto runs at the pace of its own crystal, up to 0.02 % apart. ContrAlto's UDP encapsulation
  carries whole packets, without collisions. The Altos of a room share an `EthernetHub`, on the web and on iOS.
  Between computers, `./alto-run.sh` plugs a run's Alto into ContrAlto 2's UDP cable (broadcasts on port 42424) and
  the iOS app into a cable of unicast links to the other Interims on its local network, found by Bonjour (see
  [iOS/README.md](../iOS/README.md), Ethernet); the web has no cable between computers, as a browser has no UDP
- Trident board with eight T-80 or T-300 drives, for a run that names a Trident pack, an image or a blank one
- Orbit board and Dover laser printer, for a run with `"printer": "dover"`
- Utility port: the 16 output signals of UTILOUT at 177016B. A run, or a machine of a room, with `"utilityPort": "loudspeaker"`
  has a loudspeaker plugged into it, as Pinball, Chat and Laurel expect; it is a device outside the Alto, and without the key nothing is plugged in.
  With `"utilityPort": "hytype"` it has the Diablo HyType daisy-wheel printer, the one Gypsy prints on: its sheets show in the card of the Alto, as the Dover's do
- Power: a run, or a machine of a room, with `"power": "auto+button"`, the default, starts by itself and can be powered off and on;
  `"auto"` starts by itself and has no button, and `"button"` stays off until its button is pressed
- Boot keys: a run, or a machine of a room, with `"bootKeys": ["BS", "QUOTE"]` is powered on with those keys held down, and lets go of
  them, all at once, when its boot has read them. The microcode reads BS, which asks for a boot over the Ethernet, or the disk address to boot
  from, in its first microcycles; the Ethernet boot loader reads the others, the number of the boot file, only when a Gateway offers to send one, so
  an Alto waits for its Gateway with its keys down, as its user did. BS and QUOTE bring NetExec, and an Alto needs no pack for it. The keys are held again each time
  it is powered off and on, not when its software boots it again, and a snapshot opens with the keys it was saved with

A run that names no Trident pack or no printer is an Alto without that board.

## Design

- The emulator core is deterministic, platform-free C++, written in the subset Babel converts to Java.
- Each platform supplies a thin host behind small pure interfaces (display, input, storage, timer, audio) and drives the emulation loop.
- Test-driven, in small steps, with the simplest design that works.

## Hosts

- **Web** ([Emscripten/README.md](../Emscripten/README.md)): the core in WebAssembly drawing on a canvas. The Interim Alto Lobby at
  the site's root shows as cards the rooms and then the runs of the Highlights, with a button for All, one for the Encyclopedia and one for each icon, and a search that also looks in the commands;
  `room.html?room=...` boots a room or a run, which is a room of one Alto, shows a splash until the first frame, and has a
  panel with its help and a card for each Alto with its speed, the steps of its turn with buttons that type their
  commands, the sheets of its printer, its drives and the activity of its hardware. Each Alto runs in a Web Worker of its own and those on the cable together in
  one. On a touch screen a finger moves the mouse, and the page shows its three buttons. A run is a JSON file in
  `resources/runs/` naming the system (Alto I or Alto II XM), the control RAM, the packs, the
  printer and the background, a color or an image, around the Alto's screen.
- **iPad and iPhone** ([iOS/README.md](../iOS/README.md)): one UIKit app, `iOS/Interim.xcodeproj`, that lists the same
  rooms and runs and bundles their packs locally, with edge panels for the Alto keyboard, the keyset, the mouse buttons,
  the room's info and printed pages and a card for each Alto, a hardware keyboard, a USB or Bluetooth mouse or touch, and landscape on iPad
  and iPhone.
- **InterimHost** ([cpp/InterimHost/README.md](../cpp/InterimHost/README.md)): the portable C++ every host shares, tested
  with the rest.
- **Java**: the desktop, `java/InterimJavaDesktop`, a window in Swing with the same rooms and runs, which `./run-java-desktop.sh` opens. It runs on
  `java/InterimSDK`, which `./convert.sh` regenerates from the core, the shared runs and most of InterimHost, and `./java-compile.sh` compiles.

## Disk images, ROMs and documents

None are in git (see [resources/README.md](../resources/README.md)).

- `./fetch-resources.sh` downloads the PROMs, the disk packs, the microcode sources and the CHM and bitsavers archives
  into `resources/` from pinned commits and URLs, and checks every file against `resources/MANIFEST.sha256`.
- `./fetch-resources.sh <run or room>` gets only the PROMs, none when every Alto of the demo names ROMs of its own, and the packs that the file of that run or room names, checked against the same manifest, and
  keeps what is already there. `./fetch-resources.sh list` shows the demos and which can be fetched alone: those whose packs a site has as they are, or compressed.
- `./build-ivy-pack.sh`, after it, builds the disk of the server Ivy, which no archive has and which the rooms
  `network-mail`, `network-office`, `network-poppy` and `network-photos` use (see [Tools](#tools)). Run it once, if you want those rooms: it takes from 7 to
  25 minutes. To a pack made before it had the documents of `network-poppy` or the photographs of `network-photos` it adds only
  what it lacks, in about 5 minutes each.
- `./build-indigo-pack.sh`, after `./fetch-resources.sh`, builds the disk of the server Indigo, which the room `network-new-alto` uses, in 5 to 20 minutes, once.
- `./fetch-documentation.sh` downloads the schematics and manuals, about 400 MB, into
  `resources/restricted/preservation/schematics-manuals/`. Using Interim does not need them; working on its hardware does.
- `./build-tex-pack.sh`, after `./fetch-resources.sh`, has an emulated Alto with no screen compile TeX, in 10 to 20 minutes, and leaves
  `disks/diablo/tex.dsk44` in the restricted resources, for the run `tex` and the room `network-tex`. The script that types at that Alto is
  `tools/tex-pack/compile.operator`. To make the pack again, delete it first.
- `./build-mockingbird-pack.sh`, after `./fetch-resources.sh`, does the same with Mockingbird, a program of the Dorado that we adapted to the Alto, in 15 to
  30 minutes, and leaves `disks/diablo/mockingbird.dsk44`, for the run `mockingbird`. Its script is `tools/mockingbird-pack/compile.operator`.
- `./build-straw-pack.sh`, after `./fetch-resources.sh`, does the same with Straw, in 5 to 15 minutes, and leaves `disks/diablo/straw.dsk44`, for the run `straw`. Its
  script is `tools/straw-pack/compile.operator`.
- `./build-beads-pack.sh`, after `./fetch-resources.sh`, does the same with Beads, in 3 to 10 minutes, and leaves `disks/diablo/beads.dsk44`, for the run `beads`. Its
  script is `tools/beads-pack/compile.operator`.
- `./build-shazam-pack.sh`, after `./fetch-resources.sh`, has an Alto I compile the drawing part of Smalltalk-72 and load SHAZAM, in 4 to 15 minutes, and leaves
  `disks/diablo/shazam.dsk`, for the run `shazam`. Its script is `tools/shazam-pack/compile.operator`.
- `./build-poplar-pack.sh`, after `./fetch-resources.sh`, has an Alto compile Poplar, from the text of its printed listing, in 4 to 15 minutes, and leaves
  `disks/diablo/poplar.dsk44`, for the run `poplar`. Its script is `tools/poplar-pack/compile.operator`.
- `./build-bounce-pack.sh`, after `./fetch-resources.sh`, has an Alto compile BOUNCE, from the text of its printed listing, in 1 to 5 minutes, and leaves
  `disks/diablo/bounce.dsk`, for the run `bounce`. Its script is `tools/bounce-pack/compile.operator`.
- `./build-wopr-pack.sh`, after `./fetch-resources.sh`, has an Alto compile WOPR, our own program in `bcpl/wopr`, in 1 to 5 minutes, and leaves
  `disks/diablo/wopr.dsk`, for the run `wopr`. Its script is `tools/wopr-pack/compile.operator`.
- `./build-telesil-pack.sh`, after `./fetch-resources.sh`, has an Alto compile TeleSil, of 1977, with Mesa 6 and changes of ours, in 3 to 15 minutes, and leaves
  `disks/diablo/telesil.dsk44`, for the room `network-telesil`. Its script is `tools/telesil-pack/compile.operator`.
- `tools/fetch-preservation.sh [group...]` downloads the Alto material kept for preservation (Smalltalk software,
  schematics and manuals, magazines) into `resources/restricted/preservation/<group>/`, resuming partial downloads and
  checking size, SHA-1 and MD5. With no group it fetches every group in `tools/preservation-files`.

## Tools

- `./build-splash.sh` paints the splash of the web and iOS again from the drawing of the Alto, after a change of it.
- `./build-icons.sh` paints the icons of the web and iOS again from the same drawing.
- `./build-models.sh` builds the models in 3D of [`models/`](../models/README.md) again, after a change of its program.
- `./build-sounds.sh` makes the sounds of [`sounds/`](../sounds/README.md) again, after a change of its program.
- `./build-alto-viewer.sh` makes the page that shows them in a browser, in `build/sites/alto-3d/`, as GitHub does to publish it.
- `./dsk-ls.sh pack.dsk` lists the files of an Alto Diablo pack image in SysDir's order, one per line, for scripts:
  `name,bytes,created,written`, e.g. `aclock.run,12622,1916-02-10T16:09:23Z,1988-02-15T16:22:13Z` (the times from
  the leader page, ISO 8601 in UTC, as the Alto counts them from 1901 in GMT; an Alto whose clock was never set
  counts from 0 at boot, hence the times early in 1901; empty when never set; Alto file names hold only letters,
  digits and `+-.!$`, never a comma). It builds the native tool (`cpp/InterimTools`) when needed.
- `./assemble-microcode.sh source.mu folder` makes the PROM images of an Alto II from [microcode of our own](#microcode-of-our-own), and says how many microinstructions
  and constants it has. It writes them into the folder, with the names of the chips: U53, U55 and U60 to U65 of the microcode, C0 to C3 of the constants, and ACSOURCE.OLD,
  all 0, as it has no dispatch of Nova instructions. What the hardware cannot do it refuses, with the number of the line.
  With `--mu` before the source, it reads the [language of Mu](#microcode-in-mus-language), Xerox's own microassembler, and also writes its `.MB` files.
- `./alto-run.sh run.json seconds [interface] [host address]` runs the Alto of a run file with no screen, at real time, for the seconds
  given, on the Ethernet host address given in octal or else the run's (an empty interface, `""`, is the first that broadcasts), its packs, Diablo and Trident, and its PROMs from the restricted resources (`INTERIM_RESOURCES`), or its PROMs from the folder of `resources/roms/` that its `roms` name ([Runs](../Emscripten/README.md#runs)), and says how many cycles it ran or
  where it halted, and a line for each sheet its Dover prints (`printed sheet 1`), which it does not keep. A run with `"ethernet": "udp"` is plugged into ContrAlto 2's UDP cable: the Alto's packets go out as
  broadcasts on port 42424 of the interface's subnet (the one named, or the first that is up and broadcasts) and the
  packets of the other stations on it come in, a line for each: `sent to 0 from 101, type 1000, 13 words`.
  A packet this machine cannot send, as when its network is down, is lost, as on a cable, and the Alto goes on: a second
  line says `lost: could not send it to 192.168.1.255`. Only one station per machine
  can bind port 42424, and ContrAlto drops what comes from its own IP, so a ContrAlto to talk to runs on another
  machine. Give each Alto on the cable its own `hostAddress`.
- `./build-ivy-pack.sh` builds `disks/trident/ivy.dsk300` in the restricted resources, the pack of the IFS file and mail
  server of the rooms `network-mail`, `network-office`, `network-poppy` and `network-photos`: the original TFU and IFS make it from a blank T-300 on emulated Altos with no
  screen, typed at by the scripts of `tools/ivy-pack/`. No archive has this pack, and without it the rooms do not
  start. Run it once, after `./fetch-resources.sh`; it takes from 7 to 25 minutes, depending on the computer. Run again, it
  leaves a complete pack as it is, and adds the documents of Poppy and the photographs, in about 5 minutes each, to one that lacks them. To make the
  pack again from nothing, delete it first.
- `./build-indigo-pack.sh` builds `disks/trident/indigo.dsk300` in the same way, with the scripts of `tools/indigo-pack/`: the file server of the room `network-new-alto`, with the
  files that Xerox's list for a new disk asks for, which an operator stores from `library.dsk44`. It takes from 5 to 20 minutes. To make the pack again, delete it first.
- `build/InterimTools/room-operator resources/ restricted/ room.json script [snapshot]`, built by `make -C cpp/InterimTools`,
  runs a room with no screen, as fast as the computer can, while a script works at it, a step on each line:
  `run 60000000` cycles, `type 0 Trek/B\r` at the first Alto, `save 0 file`, its Trident pack, or without one that of its drive 0, `picture 0 file.png`, its
  screen, `await 0 900000000 Alto Executive/`, which runs until that text comes onto its screen and fails if it has not in those cycles, or at once if the Alto falls into Swat,
  or `snapshot file`, the whole room as it is at that moment, its packs included. Given that file as `snapshot`, the room it carries goes
  on from there, whatever `room.json` says today. The files are in the restricted resources: packs and snapshots hold Xerox software. The ROMs that an Alto of the room names with `roms` are in `resources/`. Give a
  snapshot made again a new name: a web server may let browsers keep the old file.
  A wait looks at the screen each second of Alto time and reads it with the `SysFont.Al` of the pack in drive 0. A text that is already there
  must go and come back, so `await 0 900000000 Alto Executive/` right after typing a program's name waits until the program has
  ended. A command the Executive does itself, as `Type`, leaves its line on the screen: wait for a text of the command, or `run`.
  The progress is of the longest the script can last, so a script that waits may end before 100%.
- `tools/fetch-preservation.sh`: see [Disk images, ROMs and documents](#disk-images-roms-and-documents).
- `tools/list-runs.sh runs/` prints the run or room files of a folder as a JSON list, the web lobby's
  `runs/index.json` and `rooms/index.json`.
- `tools/bundle-runs.sh runs/ restricted/ bundle/ rooms/ backgrounds/ help/ style.css screenshots/ icon.png roms/` copies the runs, the rooms and the packs,
  screenshots, snapshots, background images and ROM images of their own the runs and the rooms name into the iOS app's bundle, with the help, its style and the icon.

## Microcode of our own

`./assemble-microcode.sh` reads a text with the names of the Alto Hardware Manual. [`microcode/sieve/sieve.mu`](../microcode/sieve/sieve.mu) is an example. It knows what that microcode uses, not all of
the Alto's functions.

- A line is a microinstruction, a directive or a comment, from `//` to the end of the line. A number is decimal, or octal with a `B` after it: `100000B`.
- A microinstruction is a list of clauses, with commas between them, maybe with a label before and the next one after: `LOOP: L<- COUNT - 1, TASK, :LOOP`. With no next one
  it goes on to the line below. `:FALSE|TRUE` are the two targets of the branch of the microinstruction before it: the second is where it goes when the condition holds.
- A clause is a load, with `<-`, or a function. A load can have several destinations, `MAR<- L<- ADDRESS + 1`, and its source is a register, a constant, `MD`, `M`,
  or what the ALU makes of one of them and `T` or 1 (`+`, `-`, `AND`, `OR`...). `X . T` is an `AND` that `T` can load. Destinations: `L`, `T`, `MAR`, `MD` and an R register, from `L`, `L LSH 1`, `L RSH 1` or `L LCY 8`, or an S register, from `M`.
  Functions: `NOP`, `TASK`, `BLOCK`, `BUS=0`, `SH<0`, `SH=0` and `ALUCY`.
- Only for one task: `EVENFIELD` (DVT), `SETMODE<-` (DHT), `DDR<-` (DWT), `XPREG<-` and `CSR<-` (CURT), `KCOMM<-` and `CLRSTAT` (KSEC).
  `SETMODE<-` takes a constant, and is a branch when the bit 0 of the constant, the low resolution, is 1.
- `.constant NAME expression` names a number, and `.register NAME number` an R register, 0 to 37B, or an S register, 41B to 77B. The tool places the constants in their PROM.
- `.task NAME`, or its number, says of which task are the microinstructions below; the first one goes to the address where that task starts.
- `.repeat times` to `.end` writes the lines between them so many times. `#` in them is the number of the copy, from 0, and `##` that of the next copy, 0 in the last.

## Microcode in Mu's language

`./assemble-microcode.sh --mu source.mu folder` reads the language of Mu, the microassembler of Xerox PARC, as its manual of March 25, 1978 describes it (*Mu: Alto Microassembler*, in
*Alto Subsystems*), and chooses the addresses of the microinstructions and the constants as Mu does. Of `AltoIICode3.mu`, Xerox's source, it makes the PROMs of the Alto II, bit for bit.

- It accepts everything in the manual's section on the source language: `#file;`, `$name$Ln1,n2,n3;`, `$name$n;`, `$name$Mn:v;`, `$name$Rn;`, `!n,k,names;`, `%mask2,mask1,init,names;` and
  `label: clause, clause;`. The lines may end as on an Alto, in a carriage return, and the formatting of Bravo is ignored. An included file is looked for in the folder of the source, with its name as it is written.
- Mu knows no name by itself, not even `L` or `TASK`. Xerox's programs take them from `AltoConsts23.mu`, which `./fetch-resources.sh` leaves in `microcode/` of the restricted resources: copy it beside the source.
- As Mu, it takes the last definition of a name. Mu does not check what the hardware cannot do; this warns of it, with the line, and writes the same: MD in the microinstruction after `MAR_` or with it, a
  `TASK` or a branch in the microinstruction after a `TASK`, a branch to an address with no microinstruction, and a reference to a constant that would be a refresh. It knows the branches that every task has, not
  those of each task, nor where `BUS` or a `SWMODE` lead. Of Xerox's `AltoIICode3.mu` it tells one: `NOVEM`, which stores in memory right after `MAR_`.
- It does not stop where Mu did for lack of room: it has no limit of names nor of characters in a statement.
- `./assemble-microcode.sh --mu source.mu file.mb` writes, in place of the PROM images, the `.MB` file that Mu writes, byte for byte. It is the one to load microcode in the control RAM with Xerox's own programs:
  `RAMLOAD`, or `PACKMU` for a program that loads it by itself. With `AltoIICode3XM.mb` in the pack, `Ramload/N AltoIICode3XM.mb/F 0/V` starts the Alto again with all its tasks in the RAM.
- It writes no listing. The `ACSOURCE.OLD` of the PROM images is all 0: microcode that runs Nova instructions needs the real one in its place.

## Sources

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
