# Third-party notices

Interim's own code, tools and texts are under the MIT license in [LICENSE](LICENSE). This file lists what comes from others.

## No affiliation

Interim is an independent, non-commercial project. It is not affiliated with, sponsored by or endorsed by Xerox, PARC, SRI International or the
Computer History Museum, nor by the authors or owners of the programs it runs.

Xerox, Alto, Smalltalk, Dynabook, Ethernet and the other names of companies, products and games in this repository may be trademarks of their
owners. They are used only to say what each thing is. "Interim Dynabook" is how Alan Kay called the Alto, and Interim has nothing to do with the
computers sold under the name Dynabook.

## In this repository

### doctest

The C++ test framework, unmodified, in `cpp/InterimTests/third-party/doctest`. Only the tests use it.

```
The MIT License (MIT)

Copyright (c) 2016-2023 Viktor Kirilov

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

### Courier 10 Pitch

The glyphs of the HyType printer's daisy wheel, in `cpp/InterimHost/hytype/DaisyWheelGlyphs.hpp`, are drawn from Bitstream's font.

```
(c) Copyright 1989-1992, Bitstream Inc., Cambridge, MA.

You are hereby granted permission under all Bitstream propriety rights
to use, copy, modify, sublicense, sell, and redistribute the 4 Bitstream
Charter (r) Type 1 outline fonts and the 4 Courier Type 1 outline fonts
for any purpose and without restriction; provided, that this notice is
left intact on all copies of such fonts and that Bitstream's trademark
is acknowledged as shown below on all unmodified copies of the 4 Charter
Type 1 fonts.

BITSTREAM CHARTER is a registered trademark of Bitstream Inc.
```

### Pictures

The [screenshots](resources/screenshots/README.md) show historical software, and two of the
[background images](resources/backgrounds/README.md) reproduce published pictures. The pictures of the
[Encyclopedia](resources/help/README.md#the-encyclopedia) show historical software too, and six of them reproduce pages and figures of
David Canfield Smith's thesis and of the manual of Gypsy, both of 1975. They belong to their owners, and Interim's license does not cover them. Each folder's
README says where they come from.

### Patches of PARC's programs

The `.patch` files in `tools/tex-pack`, `tools/mockingbird-pack` and `tools/straw-pack` are our changes to the Mesa sources of three programs of
Xerox PARC. As any patch, they quote the lines that they change and those around them, which belong to their owners: Interim's license covers only our changes.

## Not in this repository

The ROMs, disk images, microcode sources and documents of the Alto belong to Xerox, PARC and their authors. Apart from what is listed above, no copy of them is here: the scripts
download them, on each computer, from the sites that keep them, and [resources/README.md](resources/README.md) says where each one comes from and on
what terms. An app or a page built with them must not be distributed as if Interim's license covered them.

If something in this repository is yours and you want it credited in another way or removed, please open an issue.
