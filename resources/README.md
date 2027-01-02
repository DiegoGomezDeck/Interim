# Resources

The run files (`runs/`) and the room files (`rooms/`), which the web and the iOS app share, are ours and are in git: see
"Runs" and "Rooms" in `Emscripten/README.md`. So are their help texts (`help/`), which say how to do each demo, and the ROM images written for Interim (`roms/`), a
folder for each, with nothing of Xerox, which a run or a machine of a room names with its `roms`: `./assemble-microcode.sh` makes those of `roms/sieve/` of [`microcode/sieve`](../microcode/sieve/README.md) and those of `roms/pi/` of [`microcode/pi`](../microcode/pi/README.md). In git too, but
not ours to license, are the pictures of the lobby (`screenshots/`), those of the Encyclopedia (`help/encyclopedia/pictures/`) and two of the images behind the Altos (`backgrounds/`).

The rest is historical Alto material: microcode PROMs, disk images, microcode sources, documents and the CHM and
bitsavers archives. None of it is in git. These scripts download it on each machine. To use Interim only the first is needed:

- `./fetch-resources.sh` (`tools/fetch-resources.sh`): everything the emulator, its tests and its runs need. It checks every
  file against `MANIFEST.sha256`; `./fetch-resources.sh --write-manifest` rewrites the manifest instead.
  `./fetch-resources.sh list` shows the demos, and `./fetch-resources.sh <run or room>` (`tools/fetch-demo.sh`) gets the PROMs of Xerox and packs of one, when none is built here, and no PROM for one whose Altos all name ROMs of their own:
  it reads them in the file of the run or room, and finds each on the sites of `tools/fetch-resources.sh` by its path.
- `./fetch-documentation.sh`: the schematics and manuals, to work on Interim, about 400 MB: the group `schematics-manuals` of
  `tools/fetch-preservation.sh`.
- `tools/fetch-preservation.sh [group...]`: the documents and software kept for reference, into `restricted/preservation/`.

## What may be published

Interim is MIT. Only what we write is published under that license: the code, the tools, the runs, the rooms, their help texts, our microcode with its ROM images in `roms/`,
the two backgrounds with balloons, this README and `MANIFEST.sha256`. The other pictures in `screenshots/` and `backgrounds/`,
and those of the Encyclopedia, are in git and outside that license: the README of each folder, and that of `help/` for the Encyclopedia, says what they show and where they come from.
So are the listing of SIMPULAFNS and the lines of the Smalltalk-72 manual in `tools/simpulafns-pack/`, and the lines of PARC's sources that the `.patch` files in `tools/` quote. The rest is fetched
on each machine and stays out of git, so the repository can be made public at any time.

| Path | Origin | Status |
|---|---|---|
| `restricted/roms/` | Xerox PROM dumps of the Alto I (`alto-i/`) and the Alto II (`alto-ii/`), unzipped from bitsavers' `alto_firmware.zip` | Xerox material: private use, never redistributed |
| `restricted/disks/` | Diablo and Trident images from ContrAlto 2, alto_files, bitsavers, the LCM and GitHub, and packs built from the CHM archive | Xerox/PARC software: private use, never redistributed |
| `restricted/microcode/` | Alto microcode sources, via alto_files | Xerox material: private use |
| `restricted/chm/` | Computer History Museum Xerox Alto file system archive, via alto_files | CHM terms: private individuals and non-profit institutions only |
| `restricted/bitsavers/` | bitsavers.org firmware, disk images, tools and the Ethernet boot files of 11 games (`Alto_Netboot_Files.zip`) via alto_files | no license stated: private use |
| `restricted/contralto2/` | ROMs and disks bundled with ContrAlto 2 | the BSD-3 license covers ContrAlto's code, not the Xerox material it bundles |
| `restricted/preservation/` | `tools/fetch-preservation.sh` | as each origin states: private use |
| `screenshots/` | Taken with Interim, one PNG per run or room, and four of Altos inside rooms | in git; they show historical software, which Interim's license does not cover |
| `help/encyclopedia/pictures/` | Taken with Interim, and pages and figures of a thesis and a manual of 1975, as `help/README.md` says | in git; Interim's license does not cover them |
| `backgrounds/` | Two drawings with balloons, made for Interim, a photograph of ENIAC in the public domain and published pictures prepared by hand, each credited in `backgrounds/README.md` | in git; Interim's license covers the two drawings; that of ENIAC is free; the others belong to their authors and publishers |
| `restricted/backgrounds/` | Images prepared by hand that stay out of git; the scripts download none | as each image's source states: private use |
| `restricted/snapshots/` | Made by hand on the developer's machine: a room as it was at one moment, its packs included, which the `snapshots` of its room or run file name | they hold Xerox software: private use, never redistributed |
| `gpl/salto/` | SALTO simulator | GPL: reading only; no code from it goes into Interim |
| `.cache/` | Clones, downloads, the `par` tool and intermediate packs | palo (`par`) is AGPL: built and run locally, never part of Interim |

## Rules

- No file under `restricted/` or `gpl/` is compiled into Interim: ROMs and disks are loaded from files at run time.
- Tests that need them look for them under `resources/` and are skipped when they are absent.
- Code from `gpl/` and from palo is never copied or translated into Interim.

## fetch-resources.sh

Every source is pinned, by commit or by digest, so every run produces the same files:

1. Clones [alto_files](https://github.com/hsnaves/alto_files) and [Contralto2](https://github.com/jdersch/Contralto2)
   into `.cache/` at pinned commits.
2. Starts the next `restricted/` and `gpl/` in `.cache/next/` and copies the mirrors into them. The ones in use stay as
   they are until step 8, so an app built meanwhile has its disks.
3. Unzips the PROMs into `restricted/roms/` and unpacks the compressed bitsavers and ContrAlto disk images.
4. Clones [palo](https://github.com/hsnaves/palo) at a pinned commit and builds `par` three times: for Diablo 31 packs,
   for Diablo 44 packs and for 14-sector packs, with a fixed creation time so the packs it writes are reproducible.
5. Builds packs from the CHM archive with `par`, each checked against a pinned sha256. Those that take long stay in `.cache/assembled-packs/`,
   named by their sha256, and the next run takes them from there while the pin is the same and the file still has it. `--write-manifest` builds them all again:
   - `tools/chm-copydisks`, `tools/chm-copydisk-pairs` and `tools/chm-two-drive-copydisks`: CopyDisk and BFS images
     turned into Diablo packs, with the orphan pages in `tools/chm-copydisk-orphan-pages` freed first;
   - `tools/chm-boot-file-packs`: Diablo 44 packs, one per row: name, sha256, disk the OS comes from, and the files to add.
     Each file is a path in `restricted/chm/`, or `disk.dsk:file` in a pack built above, or `file.zip:path` in a zip of
     `restricted/`, or a path in `tools/`, whose `.txt` files get the line ends of the Alto (CR). `=name` after any of them
     gives the file another name in the pack.
     `gateway-indigo.dsk44` is the Gateway with `tools/gateway-pack/indigo/Pup-Network.directory`, which has the name Indigo in the place of Ivy. `library.dsk44` has the
     files that `NpDisk.cm`, Xerox's list for a new disk, asks for, and `Chat.run`: `./build-indigo-pack.sh` stores them on Indigo from it;
   - `tools/chm-program-packs`: Diablo 31 packs made by adding programs to a copy of an OS disk, one per row: name, sha256, disk
     and the files to add, named as in `tools/chm-boot-file-packs`. A file inside a CHM dump is `dump.dm!version:file`, and
     `tools/extract-from-dump` takes it out. `fred.dsk` has FRED, PrePress and Bravo, with our `tools/fred-pack/user.txt`, which gives
     Bravo the letter that the run `fred` makes. `dds.dsk` has DDS and Bravo, with the memos and recipes of our `tools/dds-pack`, `crumple.dsk` has Crumple and Bravo, with the letter of `tools/crumple-pack`, and `menuedit.dsk` has MenuEdit on a disk with BCPL, with the program of `tools/menuedit-pack`. `messenger.dsk` is the diagnostics disk with Messenger, the DMT of Easter of 1981 (file 1000 of the netboot files of bitsavers), which starts the disk when somebody calls the Alto, and the user.cm of our `tools/messenger-pack`. `office.dsk` is the non-programmers' disk with the Laurel.Profile of our `tools/office-pack`, which names the printer and the tune of new mail. `ledger.dsk` has Ledger, Mesa and Bravo, with the invented accounts of our `tools/ledger-pack`. `griffin.dsk` and `jam.dsk` have Griffin and JaM, whose files are in the museum's
     [second archive](https://xeroxparcarchive.computerhistory.org/): `parc-archive/name` is a file of `tools/parc-archive-files`, which
     has one per row: URL, name and sha256. `poppy.dsk` has Poppy and its net of documents: `local-links/` before a file takes
     `[ivy]<poppy>`, the server and directory that its links name, out of it, so that they open the copies on the pack.
     `ale.dsk` has ALE, the editor of plans to scale, and the drawing that came with it, `Details.ale`, the plan of a kitchen.
     `simmos.dsk` has SimMOS, JaM and Mesa, which run it, the circuit `bobrow.sim` of PARC, and our `tools/simmos-pack/`: a shift register
     and what goes into that circuit.
     `laurel-programs.dsk` has Laurel 6.1 with two of the programs that it runs, BASIC and Kal, and our `tools/laurel-pack/profile.txt`,
     the `Laurel.Profile` that Laurel asks for before it starts.
     `laurel-grapevine.dsk` has Laurel 6.1 with those that work with Grapevine, Maintain, NameMatch and RemoteTTY, and Chat. Its `Laurel.Profile`, in
     `tools/laurel-grapevine-pack/`, says that its users are in the registry Museum.
     `fog.dsk` has Laurel 6 with another, Fog, which does not run in Laurel 6.1, and two texts of `tools/fog-pack/` for it to measure.
     `network-watch.dsk` has GateControl and PupWatch, to watch a network.
     `tajo.dsk` has SmallAltoTajo, the windows of the programmers of Mesa, with Mesa, and Blow, one of their tools, with its list of memory chips.
     Its `user.cm` is that of Xerox's disk of Mesa 6, which gives Tajo the whole screen.
     `loom.dsk` has Loom, which draws cloth from the order of its threads, and its one pattern, with the Tools environment that it needs: the image inside
     the `Chess.run` of `games.dsk` without its first 33 pages, and the `RunMesa.run` of Mesa 5 to start it.
     `laurel-jam.dsk` has Laurel 6 with the JaM of June 1981 that runs in it, and in its mail file the letter of `tools/laurel-jam-pack/`.
     It starts from `nonprog.dsk`, whose clock has the time zone of PARC: on the OS disk, JaM shows another date.
     `sil.dsk` starts from a pack of `tools/pack-repairs`, `repaired/` and its name in place of the OS disk, and adds three drawings of the
     optical mouse to the Sil of `stancsl.dsk`. `optical-mouse.dsk` has the chip of that mouse, `NewMouseRev3.ic`, SIF, which writes it in
     the format for making chips, and Icarus, which opens it and comes from the same disk by way of `sil.dsk`. `speech-chip.dsk` has
     Icarus too, with `synth.ic`, the drawing of a chip for speech.
     `poppy-net.dsk` has the same documents with their links as they were, and `Chat.run`: `./build-ivy-pack.sh` stores them on Ivy
     from it. `cholla.dsk` has Cholla, one of its original recipes and a lot of wafers of our own, from `tools/cholla-pack/`:
     `laurel-mail/file.txt` is turned by `tools/laurel-mail-file` into a mail file of Laurel, which is what Cholla reads, and
     `+file` after it adds that file, as it is, to its last message. `ugh.dsk` has UGH, with our `tools/ugh-pack/outline.txt`, the
     outline that the run `ugh` folds and puts in order. `viewdata.dsk` has ViewData and our `tools/viewdata-pack/Test.Data`, the
     table it draws, which says what it holds in its first words. `photos-net.dsk` has six photographs in AIS files of PARC, and
     `Chat.run`, for `./build-ivy-pack.sh` to store them on Ivy too. `font-sampler.dsk` starts from the pack of the Spruce print
     server, `github/` and its name in `tools/github-disks`, and a minus before a file removes it, to make room for Bravo, ten fonts
     and six files of PARC's own font sampler. Our `tools/font-sampler-pack/` has the `user.cm` that gives Bravo the fonts and the
     document that shows them. `symmetry.dsk` starts from that pack too, and has 17 pages of symmetry patterns drawn at PARC with
     Markup, and our `tools/symmetry-pack/Groups.txt`, the command file that prints twelve of them. `kids.dsk` starts from the
     same pack and has the programs of Dick Sweet that make mazes, word searches and sums, with Mesa, which runs them, and our
     `tools/kids-pack/`: a list of animals, and `puzzle.weights`, how often a word goes in each of the eight directions, in eight
     words of 16 bits;
   - `tools/chm-14-sector-copydisks`: the files of 14-sector packs (D-machines emulating an Alto) copied to Diablo 44 packs;
   - `tools/pack-repairs`: packs with a damaged sector, whose words come from another version of the same file. One per row:
     pack, sha256, sector, CHM file, its first word, how many words, and the static addresses (octal) that moved between the
     two versions. `stancsl.dsk` had garbage in page 14 of `Executive.Run`, so its Executive hung on any command.
   - `tools/gypsy-pack/`: `gypsy.dsk`, with Gypsy (1975). No image of its pack is known, but its files are in the museum's
     [second archive](https://xeroxparcarchive.computerhistory.org/ivy/fiala/bitblt/mott/.index.html). `files` has one per row:
     URL, name in the pack and sha256; `pack` has the name of the pack and its sha256. They go into a copy of ContrAlto's `music.dsk`,
     whose OS is that of April 15, 1975: Gypsy does not start on the later ones. `tools/prepare-pack-for-1975-os` then does what
     `par` does not: that OS reads the free pages in `sys.stat`, and Gypsy wants the spare word of every file in `SysDir` to be 0.
   - `tools/pygmalion-pack/`: `pygmalion.dsk`, with Smalltalk-72 and Pygmalion (1975). No image of its pack is known: its recipe,
     [pygmalion](../recoveries/alto/pygmalion/README.md), makes it from the listing of the thesis and
     ContrAlto's `animation.dsk`. It needs `python3` and `patch`. `pack` has the name of the pack and its sha256. The pack stays in
     `resources/.cache`, so the recipe runs only once.
   - `tools/simpulafns-pack/`: `simpulafns.dsk`, with Smalltalk-72 and SIMPULAFNS (1977). No disk with it is known. `simpulafns.txt` is the listing of PARC, copied from
     [its two pages](https://archive.computerhistory.org/resources/access/text/2024/02/102805414-05-01-acc.pdf) (19 and 20 of the PDF), and `simpulafns.txt.patch` the three characters that we change in it.
     `manual.txt` has three lines of page 120 of the [Smalltalk-72 manual](https://archive.computerhistory.org/resources/access/text/2024/06/102739370-05-0004-acc.pdf) of 1976. `tools/smalltalk-72-source` writes
     them as Smalltalk-72 reads them. `pack-files` names what the pack has, all the rest from ContrAlto 2's `animation.dsk`, and `pack` its name and its sha256. The texts are PARC's, and Interim's license does not cover them.
   - `tools/poplar-pack/`: `poplar-sources.dsk44`, with all that an Alto needs to compile Poplar (1979), a Diablo 44 pack. No image of its pack is known: its recipe,
     [poplar](../recoveries/alto/poplar/README.md), makes it from the printed listing and the Mesa 5 compiler, and says what in it
     is not PARC's. We add `programs.txt`, the file that the run `poplar` puts in order. `pack` has the name of the pack and its sha256.
   - `tools/bounce-pack/`: `bounce-sources.dsk`, with all that an Alto needs to compile BOUNCE (1975). No disk with it is known: its recipe,
     [bounce](../recoveries/alto/bounce/README.md), makes it from the printed listing, sources of Gypsy and the BCPL compiler, and says what in it is not PARC's.
     `pack` has the name of the pack and its sha256.
   - `tools/wopr-pack/`: `wopr-sources.dsk`, with all that an Alto needs to compile WOPR, our own program in [`bcpl/wopr`](../bcpl/wopr/README.md), and its tests: a copy of
     alto_files' `bcpl.dsk`, the symbols of the operating system that `files` names, and what `our-files` lists. `pack` has the name of the pack and its sha256: change it, and the manifest, when
     a source changes.
   - `tools/blackjack-pack/`: `blackjack.dsk`, with BlackJack (1980) and all that it needs to play. The file with its cards is lost: its recipe,
     [blackjack](../recoveries/alto/blackjack/README.md), makes another with our drawings, and adds it to alto_files' `games.dsk`. It needs `python3`.
     `pack` has the name of the pack and its sha256.
   - `tools/tex-pack/`: `tex-sources.dsk44`, with all that an Alto needs to compile TeX (1980), a Diablo 44 pack, as a Diablo 31
     fills up before the end. `system-files` has the Mesa 6 compiler and its definitions, `files` the sources in the
     [museum](https://xeroxparcarchive.computerhistory.org/cyan/tex/mesatex79sources/.index.html), one per row: URL, name and sha256. The three `.patch` files are our changes, with LF where the Alto has CR.
     TeX reads the widths of the letters in `.tfm` files, and those of 1980 are lost: `tools/tex-metrics` makes them, as `metrics` lists,
     from the fonts of the Dover called Clover (`clover.fonts`, 38 MB, the same that the Trident `spruce-server.dsk300` has), which print the
     pages, or from the metrics of Computer Modern of December 1980 in the directory of Tioga. `demo.tex`, `math.tex` and `compile-tex.cm` are ours.
   - `tools/mockingbird-pack/`: `mockingbird-sources.dsk44`, with all that an Alto needs to compile Mockingbird (1982), laid out as `tools/tex-pack/` is.
     Mockingbird is a program of the Dorado, not of the Alto: ours is a backport. `files` has its sources, those of the graphics of Cedar that it draws with,
     its fonts and three scores, all from the [museum](https://xeroxparcarchive.computerhistory.org/_cd8_/mockingbird/.index.html). `system-files` has the Mesa 6 compiler and,
     from `mesa6.dsk44`, its floating point. The three `.patch` files put the picture of the screen in the extended memory (`ScreenImpl`), draw white letters
     on black in the way of the Alto (`AltoDeviceImpl`) and say that there is no microcode for the synthesizer (`MusicProcess`). `compile-mockingbird.cm` is ours.
   - `tools/straw-pack/`: `straw-sources.dsk44`, with all that an Alto needs to compile Straw (1980), laid out as `tools/tex-pack/` is. `files` has its sources,
     its fonts and two pages, all from the [museum](https://xeroxparcarchive.computerhistory.org/indigo/straw/.index.html). Its manual says that it worked on Altos, but
     the sources that survive are later and stop there. The `.patch` files make them draw on an Alto again (`BitmapFns`, `BoxFns`, `TextFns` and
     `HalftoneImpl`, with `Straw0`, which asks for less extended memory), `Straw1` accepts very thin pictures and `Straw.config` binds it all. `AltoBlt`, `LongFSP`, the storage in
     the extended memory, and `RealConvert`, whose original is lost, are ours, as `compile-straw.cm` and `sphere.press`, a photograph that a program of ours computed. It names a printing screen, without which Straw saves a photograph that opens again all black.
   - `tools/telesil-pack/`: `telesil-sources.dsk44`, with all that an Alto needs to compile TeleSil (1977), laid out as `tools/tex-pack/` is. Its image is of Mesa 3, whose
     RunMesa is lost, so ours is an adaptation to Mesa 6. `files` has its sources, its pictures in a dump, the font of its circuits, and the binder and the Pup package of Mesa 6,
     all from the [museum](https://xeroxparcarchive.computerhistory.org/indigo/telesil/.index.html); `system-files` has the compiler, its definitions and the fonts, from `mesa6.dsk44`, whose binder
     stops in Swat. The `.patch` files are our changes for Mesa 6. Ours too are the pieces that it no longer has: `RectangleDefs` and `Rectangles`, which draw letters with BITBLT, `SchedDefs`, the interface
     of TeleSil's own scheduler, `IdleDefs` and `IdleKeys`, what runs while the keyboard waits, and `OldPupDefs` and `OldPup`, the Pup streams of 1977 over those of 1980.
   - `tools/beads-pack/`: `beads-sources.dsk44`, with all that an Alto needs to compile Beads (1980), laid out as `tools/tex-pack/` is. `files` has its sources, as they are,
     and four of its drawings, all from the [museum](https://xeroxparcarchive.computerhistory.org/indigo/beads/.index.html). `system-files` has the Mesa 5 compiler,
     from `Mesa5-DP0.dsk44` and `Mesa5-DP1.dsk44`, the two packs of one disk. Only `compile-beads.cm` is ours.
   - `tools/grapevine-pack/`: the packs of two Grapevine servers (1983), with the registry of PARC as it was found. `files` has the disk of the server Chelois,
     which its authors kept to make new servers from, in the [museum](https://xeroxparcarchive.computerhistory.org/indigo/grapevine/.index.html). It is a CopyDisk image of two drives, `grapevine-dp0.dsk`
     and `grapevine-dp1.dsk`. A new server starts from the same disk without its registry, its queues and its mail, as the manual of its administrators says:
     `grapevine-new-dp0.dsk` is the drive 0 without the files of `files-of-a-used-server`, and its drive 1 is that of Chelois. The first server of a network has nobody to copy from, and makes its registry from Mesa's debugger, which needs
     the module that has the procedure: `grapevine-first-dp0.dsk` is `grapevine-new-dp0.dsk` with `RegRestart.bcd`. `packs` pins the four to a sha256.
   - `tools/shazam-pack/`: `shazam-sources.dsk`, a Diablo 31 pack with all that an Alto I needs to make SHAZAM (1975). `pack-files` names what it has, nearly all from
     ContrAlto 2's `animation.dsk`: its OS of 1975, the assembler, the modules of Smalltalk-72 and `shazam.sm`. `files` has, from
     [altorb](https://github.com/sumim/altorb) pinned by commit, the correction of `adisp.sr`, without which its two windows overlap, and `shazamfix.sm`, the definitions that
     the disk lacks. `shazammenus` is altorb's too: the pictures of the menus, whose file is lost, drawn again from a film of 1975, as its `setup/shazammenus.rb` writes them.
     `basketball.movie` is an original movie of SHAZAM, from ContrAlto 2's `music.dsk`.
     `VMEM` is a copy of `OVMEM`, `AALLDEFS` is `ALLDEFS` without the editor, to make room, and `compile-shazam.cm` is ours: it assembles only the modules whose
     `.BR` on the disk is missing or older than its source, and gives the same Smalltalk, byte for byte, as assembling them all.
6. Places the disks (see below), downloading `tools/github-disks` (sha256) into `.cache/downloads/` first.
7. Verifies `MANIFEST.sha256`, or writes it with `--write-manifest`. If a file differs, it stops here and changes nothing.
   What could not be downloaded, or is no longer the pinned file, is left out, with the packs that need it, unless the file
   installed before is still good. `--write-manifest` needs every file.
8. Replaces `restricted/` and `gpl/` with the next ones, except `restricted/screenshots/`, `restricted/preservation/`,
   `restricted/backgrounds/`, `restricted/snapshots/` and the packs of Ivy, Indigo, TeX, Mockingbird, Straw, Beads, SHAZAM, Poplar, BOUNCE, WOPR and TeleSil, and says what it downloaded and which files are new, changed or removed.
   Schematics and manuals that an earlier version placed in `restricted/bitsavers/` move to where `./fetch-documentation.sh` keeps them.
   If it left anything out, it ends with status 1 and a list of what: every other run and room works. Run it again later to get the rest:
   it downloads only what is missing. A site that does not answer is asked once each time.

A new disk means a new line in its `tools/` file, then `./fetch-resources.sh --write-manifest` and a commit
of the manifest. A new site it comes from means a new `Credit` in `cpp/InterimHost/credits/Credits.cpp`, which the web page and the
iOS app show. A new pack that a run or a room names means a new `Origin` in `cpp/InterimHost/credits/Origins.cpp`, which says where that pack comes from:
`PackOriginsTest` fails without it.

## Disks

`restricted/disks/diablo/` holds every distinct Diablo image once (by sha256), `.dsk` for Diablo 31 and `.dsk44` for
Diablo 44, in `good/`, `repaired/` and `damaged/` as alto_files classifies them; the downloaded and the CHM-built packs
are in `good/`, and those of `tools/pack-repairs` in `repaired/`, with the original still in `good/`.
`blank.dsk`, an empty Diablo 31 pack, all zeros, is made by `fetch-resources.sh`.
An image whose name is taken by a different one gets its origin as a suffix (`xmsmall-alto-files.dsk`);
`.cache/placed-disks.log` lists the copies left out as duplicates. `restricted/disks/trident/` holds the Trident packs.
`ivy.dsk300`, comes in no archive: `./build-ivy-pack.sh` builds it, once, after `./fetch-resources.sh`,
and completes one made before it had the documents of Poppy or the photographs.
`indigo.dsk300`, of the room `network-new-alto`, comes in none either: `./build-indigo-pack.sh` builds it, once, in the same way.
Each build is a new pack, with its own dates, so `MANIFEST.sha256` does not list it, and `./fetch-resources.sh` keeps it.

`restricted/disks/diablo/tex.dsk44`, with TeX (1980) compiled, comes in no archive either. `./build-tex-pack.sh` makes it, once,
after `./fetch-resources.sh`: an Alto with no screen installs its OS, compiles and binds the sources of `tex-sources.dsk44`, in 10 to 20 minutes.
It is not in `MANIFEST.sha256`, and `./fetch-resources.sh` keeps it.

`restricted/disks/diablo/mockingbird.dsk44`, with Mockingbird compiled for the Alto, is made in the same way from `mockingbird-sources.dsk44`,
once, by `./build-mockingbird-pack.sh`, in 15 to 30 minutes, and is kept too. So is `restricted/disks/diablo/straw.dsk44`, with Straw, made from `straw-sources.dsk44` by
`./build-straw-pack.sh`, in 5 to 15 minutes, and `restricted/disks/diablo/beads.dsk44`, with Beads, made from `beads-sources.dsk44` by `./build-beads-pack.sh`, in 3 to 10 minutes. `restricted/disks/diablo/shazam.dsk`, with SHAZAM, is made from
`shazam-sources.dsk` by `./build-shazam-pack.sh`, in 4 to 15 minutes, and `restricted/disks/diablo/poplar.dsk44`, with Poplar, from
`poplar-sources.dsk44` by `./build-poplar-pack.sh`, in 4 to 15 minutes, `restricted/disks/diablo/bounce.dsk`, with BOUNCE, from
`bounce-sources.dsk` by `./build-bounce-pack.sh`, in 1 to 5 minutes, `restricted/disks/diablo/wopr.dsk`, with WOPR, from
`wopr-sources.dsk` by `./build-wopr-pack.sh`, in 1 to 5 minutes, and `restricted/disks/diablo/telesil.dsk44`, with TeleSil, from
`telesil-sources.dsk44` by `./build-telesil-pack.sh`, in 3 to 15 minutes.

## Preservation

`tools/preservation-files` lists, one row per file, its group, URL, path, bytes, SHA-1 and MD5.
`tools/fetch-preservation.sh` resumes partial downloads, checks every file and never deletes: a row taken out of the list
leaves its file on disk until removed by hand. The groups keep only what documents how the Alto works or what runs on it:

- `schematics-manuals`: schematics, manuals, memos, microcode listings, patents and board photos;
- `software-smalltalk`: Smalltalk software and sources from the CHM archive;
- `magazines`: the BYTE issues of August 1981 (Smalltalk-80) and September 1981 ("The Xerox Alto Computer").
