# AltoAlan

A Xerox Alto emulator, named for Alan Kay, aiming to run all Alto software and every Smalltalk from 72 to 80.

## Goals

- Run every known Alto Smalltalk: Smalltalk-72 (Animation and Music), Smalltalk-76 (standard and XM) and the Alto Smalltalk-80 releases.
- Run the rest of the Alto software: Alto OS, BCPL tools, Bravo, Laurel, games.
- One core, three targets: native C++, WebAssembly (Emscripten) and Java (converted with Babel).

## Status

Starting. Nothing runs yet.

## Emulated hardware (planned)

- Alto I and Alto II XM CPU, microcode ROM and control RAM
- 256 KW of main memory in 64 KW banks
- Two Diablo 31/44 drives
- Display, cursor, keyboard, mouse and keyset
- Audio DAC (Smalltalk-72 Music System)
- Ethernet (later)

## Design

- The emulator core is deterministic, platform-free C++, written in the subset Babel converts to Java.
- Each platform supplies a thin host behind small pure interfaces (display, input, storage, timer, audio) and drives the emulation loop.
- Test-driven, in small steps, with the simplest design that works.

## Disk images and ROMs

Not included. Alto disk images and PROM contents are available from bitsavers.org and the Computer History Museum's Xerox Alto archive.

## Tools

- `./dsk-ls.sh pack.dsk` lists the files of an Alto Diablo pack image in SysDir's order, one per line, for scripts:
  `name,bytes,created,written`, e.g. `aclock.run,12622,1916-02-10T16:09:23Z,1988-02-15T16:22:13Z` (the times from
  the leader page, ISO 8601 in UTC, as the Alto counts them from 1901 in GMT; an Alto whose clock was never set
  counts from 0 at boot, hence the times early in 1901; empty when never set; Alto file names hold only letters,
  digits and `+-.!$`, never a comma). It builds the native tool (`cpp/AltoAlanTools`) when needed.

## References

- [ContrAlto 2](https://github.com/jdersch/Contralto2) by Josh Dersch, the reference emulator (BSD-3-Clause)
- [MAME alto2](https://github.com/mamedev/mame/tree/master/src/devices/cpu/alto2), for the hardware structure
- [Bitsavers Alto documentation](http://www.bitsavers.org/pdf/xerox/alto/)
- [CHM Xerox Alto file system archive](https://xeroxalto.computerhistory.org/)

## License

MIT. See [LICENSE](LICENSE).
