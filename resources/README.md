# Resources

Historical Alto material: microcode PROMs, disk images, microcode sources and the CHM and bitsavers archives.
None of it is in git. `tools/fetch-resources.sh` downloads it from pinned commits and verifies every file
against `MANIFEST.sha256`.

## What may be published

AltoAlan is MIT. Only what we write is published under that license: the code, the tools, this README and
`MANIFEST.sha256`. The rest is fetched on each machine and stays out of git, so the repository can be made
public at any time.

| Path | Origin | Status |
|---|---|---|
| `restricted/roms/` | Xerox PROM dumps, via bitsavers (`alto_firmware.zip`) | Xerox material: private use, never redistributed |
| `restricted/disks/` | Diablo and Trident images from ContrAlto 2, alto_files, bitsavers and the LCM | Xerox/PARC software: private use, never redistributed |
| `restricted/microcode/` | Alto microcode sources, via alto_files | Xerox material: private use |
| `restricted/chm/` | Computer History Museum Xerox Alto file system archive, via alto_files | CHM terms: private individuals and non-profit institutions only |
| `restricted/bitsavers/` | bitsavers.org originals, via alto_files | no license stated: private use |
| `restricted/contralto2/` | ROMs and disks bundled with ContrAlto 2 | the BSD-3 license covers ContrAlto's code, not the Xerox material it bundles |
| `gpl/salto/` | SALTO simulator | GPL: reading only; no code from it goes into AltoAlan |

## Rules

- No file under `restricted/` or `gpl/` is compiled into AltoAlan: ROMs and disks are loaded from files at run time.
- Tests that need them look for them under `resources/` and are skipped when they are absent.
- Code from `gpl/` is never copied or translated into AltoAlan.

## Disks

`restricted/disks/diablo/` holds every distinct image once (by sha256), in `good/`, `repaired/` and `damaged/`
as alto_files classifies them. An image whose name is taken by a different one gets its origin as a suffix
(`xmsmall-alto-files.dsk`).
