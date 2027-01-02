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

### altorb

The pictures of the menus of SHAZAM, in `tools/shazam-pack/shazammenus`, are those of [altorb](https://github.com/sumim/altorb), as its `setup/shazammenus.rb` writes them. `./fetch-resources.sh` downloads the
rest of what SHAZAM needs of altorb.

```
BSD 3-Clause License

Copyright (c) 2026, the altorb authors

ucode.rb, urom.rb and udis.rb contain code translated from Contralto2
(https://github.com/jdersch/Contralto2), which carries these notices:
  Copyright (c) 2016-2020 Living Computers: Museum+Labs
  Copyright (c) 2016-2024, Josh Dersch
and the same license as below.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its
   contributors may be used to endorse or promote products derived from
   this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

----
Not covered by this license: the Alto ROM images, disk images and the software
on them, which are Xerox's. They are not part of altorb.
```

### Pictures

The [screenshots](resources/screenshots/README.md) and the [moving picture](docs/interim.gif) of the README show historical software, and two of the
[background images](resources/backgrounds/README.md) reproduce published pictures. That of ENIAC is a U.S. Army Photo, in the public domain. The pictures of the
[Encyclopedia](resources/help/README.md#the-encyclopedia) show historical software too, and six of them reproduce pages and figures of
David Canfield Smith's thesis and of the manual of Gypsy, both of 1975. The screen of the [models](models/README.md) shows Smalltalk-76. They belong to their owners, and Interim's license does not cover them. The README of
each folder of `resources/` says where its pictures come from; the moving picture was taken with Interim.

### Patches of PARC's programs

The `.patch` files in `tools/tex-pack`, `tools/mockingbird-pack`, `tools/straw-pack` and `tools/telesil-pack` are our changes to the Mesa sources of four programs of
Xerox PARC. As any patch, they quote the lines that they change and those around them, which belong to their owners: Interim's license covers only our changes.

### SIMPULAFNS

`tools/simpulafns-pack/simpulafns.txt` is a program of Xerox PARC in Smalltalk-72, copied from [two pages](https://archive.computerhistory.org/resources/access/text/2024/02/102805414-05-01-acc.pdf) printed there on
January 5, 1977, 19 and 20 of the PDF, which the Computer History Museum keeps (102805414). `manual.txt`, beside it, has three lines of page 120 of the
[Smalltalk-72 Instruction Manual](https://archive.computerhistory.org/resources/access/text/2024/06/102739370-05-0004-acc.pdf), edited by Adele Goldberg and Alan Kay, copyright 1976 by Xerox Corporation.
Both belong to their owners, and Interim's license does not cover them. The `.patch` file is our change to the first.

### The recipes in `recoveries/`

[`recoveries/`](recoveries/README.md) rebuilds programs of Xerox PARC with files that its scripts download. Our scripts, lists and notes there are under Interim's license, which does not cover:

- The [listing of Pygmalion](recoveries/alto/pygmalion/README.md#whose-it-is), the work of David Canfield Smith, typed in from his thesis of 1975.
- The [listing of Poplar](recoveries/alto/poplar/README.md#whose-it-is), the work of Jim Morris, Eric Schmidt and Philip Wadler at Xerox PARC, typed in from the scans of the Computer History Museum, whose
  [terms](https://computerhistory.org/terms/) do not allow commercial use.
- The [listing of BOUNCE](recoveries/alto/bounce/README.md#whose-it-is), the work of Bob Metcalfe at Xerox PARC, typed in from the scans of "Alto Packages", of June 30, 1975.
- The drawing of the [chip of the optical mouse](recoveries/alto/optical-mouse/README.md), made at Xerox PARC, which two pictures there show.
- The programs, fonts and pictures that the screenshots and the [wallpapers](recoveries/alto/wallpapers/README.md) show.
- The lines of PARC's programs that the `.patch` files quote: only our changes are ours.

## In the page of the Alto in 3D

`build-alto-viewer.sh` downloads [model-viewer](https://github.com/google/model-viewer) 4.4.0, copyright Google LLC, and puts it unmodified in the page, with its Apache License 2.0 beside it, in `model-viewer.LICENSE`.
The library holds others, such as three.js and Lit; their notices are inside its file.

## Not in this repository

The ROMs, disk images, microcode sources and documents of the Alto belong to Xerox, PARC and their authors. Apart from what is listed above, no copy of them is here: the scripts
download them, on each computer, from the sites that keep them, and [resources/README.md](resources/README.md) says where each one comes from and on
what terms. An app or a page built with them must not be distributed as if Interim's license covered them.

If something in this repository is yours and you want it credited in another way or removed, please open an issue.
