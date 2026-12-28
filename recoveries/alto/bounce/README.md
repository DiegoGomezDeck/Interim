# BOUNCE, a ball that you shove with the mouse (1975)

[More recipes: other software of Xerox PARC, running again](../../README.md)

To see it in [Interim](https://github.com/DiegoGomezDeck/Interim), our own emulator, open the demo `bounce`.

Bob Metcalfe, co-inventor of Ethernet, wrote BOUNCE at Xerox PARC as an example of how a program for the Alto does several things at once. It is printed in "Alto Packages", a manual of June 30, 1975, after the
pages on the process primitives, the procedures that make it possible. The pointer of the mouse becomes a ball: you shove it, and it bounces from edge to edge for ever.

No disk with BOUNCE is known. This recipe types its program in from the paper and has an Alto compile it, with the process primitives that are in the sources of the editor Gypsy and one small file of ours.

<img src="images/ball.png" width="48%" alt="The ball, a black square, on a white screen, and at the top its position, in lines that begin with Cursor XY"> <img src="images/listing.png" width="48%" alt="The beginning of the program BOUNCE on the screen of the Alto">

On the left, the ball on its way, and where it is, in octal. On the right, the program on the screen of the Alto. Both in Interim.

**There is no Xerox disk here**, only a script, these notes, a file of ours and the text of the listing. The script downloads the rest from the sites that publish it. The
Computer History Museum offers its files for non-commercial use only: read its terms before you run the script.

## Build the pack

You need `bash`, `curl`, `tar`, `shasum` and a C compiler.

```sh
./build-bounce-pack.sh
```

It writes `bounce.dsk`, a Diablo 31 pack, and checks that it has the sha256 it had for us. The pack has the sources, and the compiler, but not BOUNCE yet: your Alto makes it.

## Use it

We ran it in Interim, as an Alto II with 1K of control RAM. We did not try another emulator. Load `bounce.dsk` in drive 0.

1. Type `@compile-bounce.cm@` and Return. In less than two minutes the Alto compiles the three parts, assembles the fourth and joins them. At the end the screen says `// BOUNCE is compiled`.
2. Type `Bounce` and Return. The ball waits in the top left corner.
3. Move the mouse with a jerk. The ball goes that way, and each shove adds to its speed or takes from it. Nothing else slows it down. It only stops if it hits the corner where it began.
4. Left Shift and SWAT go back to the Executive, as BOUNCE has no way to end.

`Type bounce.c` shows the program.

BOUNCE puts the registers of the mouse back to zero at each field of the screen, 60 times a second, and takes what is in them as a shove. An emulator has to tell the Alto how much the mouse moved. If it tells
where the pointer is, the ball only goes to the right and down.

## What is whose

| File | What it is |
| --- | --- |
| `bounce.c` | Metcalfe's program, as it is printed on pages 29 and 30 of the manual. We did not change a letter |
| `proc.c`, `ml1.a` | The process primitives, by Butler Lampson and Bob Metcalfe, from the sources of Gypsy, of October 4, 1975, as they are |
| `Sys.bk` | A file of definitions of the operating system, which `proc.c` asks for and the disk with BCPL does not have |
| `procglue.c` | Ours |
| `compile-bounce.cm` | Ours, the commands that compile it |

- **The listing.** We copied it from the scans, with an AI, and compared it with them again. Two places are broken on the paper: a digit of `@#453=#401`, which is what the note beside it says, Swat and parity, and the word `processes` in a note. The tabs are ours.
- **The process primitives.** The listing asks for `procc` and `proca`, of June 1975, which we did not find. Those of Gypsy are four months later. A note in `ml1.a` says that some of it was cut out.
- **What we wrote.** `procglue.c` has what was left without a home: `InitProcessSystem` and `WakeUp`, which the manual describes, and the names that the operating system had in 1975, joined to those that it has in this later one.
  The `InitProcessSystem` of the manual does three things. Ours does one, putting the interrupts back when the program ends. The primitives of Gypsy do another, and the third, a trap for a stack that overflows, we left out.
  It also looks at the keys left Shift and SWAT each time that BOUNCE writes a line. The operating system ends a program wherever it is, and if that was inside a process, with its small stack, BOUNCE did not end: it happened in 14 of the 73 presses that we tried, and in none since.
- **The tools.** The compiler is of May 1977 and the assembler of November 1978, both later than the program.

## Whose it is

**The listing is the work of Bob Metcalfe, at Xerox PARC. It is not ours, and the MIT license of this repository does not cover it.** We copy it so that it is not lost.
If the listing is yours and you want it out of here, tell us.

## To read

- [Alto Packages](https://archive.org/details/bitsavers_xeroxaltomsJun75_2001697), of June 30, 1975: the process primitives and BOUNCE are on its pages 26 to 30
- [The sources of Gypsy](https://xeroxparcarchive.computerhistory.org/ivy/fiala/bitblt/mott/GYPSYSOURCES.DM!1_/.index.html), in the archive of PARC
- [Gypsy](../gypsy/README.md), the recipe of the editor that the process primitives come from

## Thanks

To Bob Metcalfe and Butler Lampson; to bitsavers, for the scans of the manual; to hsnaves, for [palo](https://github.com/hsnaves/palo) and [alto_files](https://github.com/hsnaves/alto_files);
to PARC and the Computer History Museum, for the archives.

The script, `procglue.c`, `compile-bounce.cm` and these notes are under the [MIT license](../../LICENSE). It does not cover the listing nor the files that the script downloads.
