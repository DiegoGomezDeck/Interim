# TeleSil, two people on one drawing (1977)

[More recipes: other software of Xerox PARC, running again](../../README.md)

To see it in [Interim](https://github.com/DiegoGomezDeck/Interim), our own emulator, open the demo `network-telesil`: two Altos on one cable. Their disk is the one of this recipe, already compiled.

**This recipe builds on another one: [Mesa 6](../mesa-6/README.md).** The compiler, its definitions and the fonts come from its pack.

**What runs here is our adaptation, not the program of 1977 as it was.** The TeleSil that survives needs a piece of Mesa 3 that we did not find anywhere. So an Alto compiles its sources again with Mesa 6, of 1980, with lines that we changed in
seven of its eight files, and seven files that we wrote.

Two people, each at an Alto, work on the same page. Each one draws lines, boxes and gray areas, and writes, and it all shows on both screens, through the Ethernet.

<img src="images/alan.png" width="48%" alt="A page with dots: the drawing of two Altos named Alan and Adele, joined by a line named Ethernet, and below the words Adele wrote this, in a box"> <img src="images/adele.png" width="48%" alt="The same page, on the other Alto">

The screens of the two Altos: the one of Alan, who drew the Altos and the cable, and the one of Adele, who wrote the last text and drew the box around it.

<img src="images/widepict.png" width="48%" alt="A page with a frame around it: black, gray and white boxes, a thick line, the word text in many places, and three lines in Helvetica of 8, 10 and 12 points">

A picture of PARC that came with TeleSil, `WidePict`.

**There is no Xerox software here**, only a script, our changes, our files and these notes. The changes quote the lines of PARC that they replace, as [Whose it is](#whose-it-is) says. The script downloads the files from the site that publishes them. The
Computer History Museum offers its files for non-commercial use only: read its terms before you run the script.

## What was new

- **One page for several people.** Today we call it a shared whiteboard. Sil was the program of PARC to draw circuits; TeleSil makes a drawing like those a common one.
- **What travels is what you do.** A line goes to the other Alto as a small order, and so do a text and the movement of your pointer. The whole picture goes only at the start, or when somebody opens another one.
- **The turn passes by itself.** Only one person draws at a time. When you press a button or a key, your Alto asks the others for the control.

The sources have names and dates. The first is N. Wirth, on June 1, 1977. We take him for Niklaus Wirth, the author of Pascal. No source that we found says it: we deduce it from two facts. In January 1977 he was [at PARC on a sabbatical](https://softwarepreservation.computerhistory.org/mesa/), and in February he wrote there [sample programs in Mesa](https://softwarepreservation.computerhistory.org/mesa/doc/parc/Wirth-SoME_SAmple_Programs-1977.pdf), the language of TeleSil. After him come S. Andler, C. Geschke, E. Satterthwaite, R. Johnsson and J. Sandman, until October 20.

## What was missing

**The program that starts it.** `telesil.image` is of Mesa 3, of October 1977. It needs the RunMesa of those weeks, and the oldest one that we found is of August 1978, for another format. We went through the list of all the files in the archive of PARC, and looked inside its programs and 123 disks.

**Pieces that Mesa 6 no longer has.** They are in [`ours`](ours), about 450 lines:

| File | Stands for |
|---|---|
| `RectangleDefs`, `Rectangles` | The rectangles of the screen of 1977. They draw each letter with BITBLT |
| `OldPupDefs`, `OldPup` | The network as TeleSil knew it, on top of PARC's package of 1980 |
| `IdleDefs`, `IdleKeys` | What runs while the keyboard waits |
| `SchedDefs` | The interface of TeleSil's own scheduler. The original is lost: we took it from how the sources use it |

`TeleSil.config`, which joins it all, is ours too.

**Lines of PARC that Mesa 6 does not accept.** They are in [`patches`](patches):

| Source | What changed |
|---|---|
| `TeleSilDefs`, `TeleSilDisplay` | The lists of the files that they use |
| `TeleSilIO`, `TeleSilMain` | Names are opened in another way, a type is written out, and `TeleSilMain` calls the debugger by its new name |
| `TeleSilInit` | How it asks for the fonts |
| `TeleSilPup` | `PupDefs` is now `OldPupDefs`, which the script changes, and a few lines more |
| `TeleSilResident` | How the pointer follows the mouse, and how it lets the network work |

`TeleSilProcDefs` is as it was.

**A Binder that works.** The one on the pack of Mesa 6 fell into the debugger with everything we gave it. The script takes another one from the archive.

So the packets on the cable are those of 1980, and we could not check them against a TeleSil of 1977. The commands and what you see are those of the sources.

## Build the pack

You need `bash`, `curl`, `tar`, `patch`, `python3`, `shasum` and a C compiler. The script needs the folders `alto/mesa-6` and `alto/shared` beside this one, so clone the whole repository.

```sh
./build-telesil-pack.sh
```

It writes `telesil.dsk44`, a Diablo 44 pack with the sources, and checks that it has the sha256 it had for us.

## Compile it

It needs an Alto II with 3K of control RAM. All this was on our own emulator, [Interim](https://github.com/DiegoGomezDeck/Interim), and on no other one. Load `telesil.dsk44` in drive 0, as a Diablo 44.

1. Type `Install` and Return. Answer `n` to the long dialog, give your name and a name for the disk, and answer `n` to the password. The Alto starts again.
2. Type `@compile-telesil.cm@` and Return. It takes about 7 minutes on a real Alto, and less on an emulator without a speed limit.

## Use it

You need two Altos on the same Ethernet, each with a copy of the compiled pack. Here they are number 101 and number 102, in octal.

1. On both, type `Mesa TeleSil` and Return. A white page with dots comes up.
2. On 101 press CTRL-E and then `L`, for Listen. Give your name and Return.
3. On 102 press CTRL-E and then `C`, for Connect. Type `101#` and Return, and then your name and Return.
4. 101 says who calls. Press `y`. Both show the page of 101, and from now on it is of the two.

Then, on either one:

- **A line**: hold YELLOW, the middle button, and move, across or down. With SHIFT it is a box, and with CTRL a gray area.
- **A text**: leave the pointer where it goes, type it and press Return.
- **Choose something**: BLUE, the right button, on it. Held, it chooses an area.
- **Move, copy, delete**: hold RED, the left button, to move what is chosen, and with SHIFT to copy it. DEL deletes it.
- **Open a picture**: CTRL-I, its name without `.telesil`, and Return. If there is a drawing, it asks for a `y` first. The disk has `WidePict`, `Gates`, `Borders`, `Grid`, `Arrows`, `Test` and `TestText`, all of PARC.
- **Disconnect**: CTRL-E and `D`.
- **Leave**: CTRL-Q, and `y` if it asks.

If the last one to draw was the other person, press the button and wait for the arrow to turn gray before you move: the line starts where the pointer is when the turn arrives.

## What we did not try

- More than two Altos.
- To save a drawing, or to print it.
- ContrAlto 2, or a real Alto.

## Whose it is

TeleSil is the work of its authors at Xerox PARC. As any patch, those in [`patches`](patches) quote the lines that they replace, and nothing else of the sources: 64 lines, which belong to their owners. What we put in their place often repeats part of them. The [MIT license](../../LICENSE) covers the script, the files in [`ours`](ours),
our changes and these notes. It does not cover those lines, or the files that the script downloads.

## To read

- [The files of TeleSil](https://xeroxparcarchive.computerhistory.org/indigo/telesil/.index.html), in the archive of PARC
- [The history of Mesa](https://softwarepreservation.computerhistory.org/mesa/), with the visit of Wirth, at the Computer History Museum

## Thanks

To the authors of TeleSil; to hsnaves, for [palo](https://github.com/hsnaves/palo) and [alto_files](https://github.com/hsnaves/alto_files); to PARC and the Computer History Museum, for the archive.
