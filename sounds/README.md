# Sounds

How an Alto sounded, one component at a time: its fans, its disk drive and its printers.

These sounds are synthesized by a [program](program) of ours, after what we measured in the sound of published recordings. No piece of those recordings is here.

| Sound | Seconds | What it is |
|---|---|---|
| [`alto-fans.m4a`](alto-fans.m4a) | 6 | The fans of the Alto, with its disk stopped |
| [`disk-air.m4a`](disk-air.m4a) | 6 | The air that the Diablo 31 drive moves at full speed |
| [`disk-note.m4a`](disk-note.m4a) | 6 | The note that it sings over that air |
| [`disk-start.m4a`](disk-start.m4a) | 22 | The disk gains speed. The real drive takes about 50 seconds to be ready |
| [`heads-load.m4a`](heads-load.m4a) | 2 | The heads come down on the disk |
| [`heads-seek.m4a`](heads-seek.m4a) | 7.5 | The heads go from track to track while the Alto boots: the rattle of the disk |
| [`disk-stop.m4a`](disk-stop.m4a) | 11 | The disk brakes until it stops |
| [`hytype.m4a`](hytype.m4a) | 4.4 | The HyType, the daisy wheel printer, types "COMPUTER AIDED EDITING" in bold: eight strikes a letter |
| [`dover.m4a`](dover.m4a) | 16 | The Dover, the laser printer, prints five sheets: its motors start, each sheet knocks twice, and the motors stop. Made after its forerunner |

To hear one, open it here and press "Download raw file". All have the same peak, to hear each one well: how loud one is beside another is not real.

## What is measured

| What | Measure | Recording |
|---|---|---|
| Fans | Tones at 118, 236, 554, 683 and 1092 Hz over their air | Parts [3](https://www.youtube.com/watch?v=PR5LkQugBE0&t=794s), [8](https://www.youtube.com/watch?v=9OQMhvArI9g&t=379s) and [16](https://www.youtube.com/watch?v=adEr2aRwHnI&t=251s), with the disk stopped |
| Note of the disk | 625 Hz, 25 times its 25 turns a second, and other multiples of the turn | Parts [3](https://www.youtube.com/watch?v=PR5LkQugBE0&t=839s) and [8](https://www.youtube.com/watch?v=9OQMhvArI9g&t=430s), and [Michele's Haunted Diablo Drive](https://www.youtube.com/watch?v=yLocGtRxhp8&t=1270s) |
| Start | It comes near 29.3 turns a second, 17 % too fast, and then goes down to 25 | Part [16](https://www.youtube.com/watch?v=adEr2aRwHnI&t=263s) |
| Heads coming down | Three strikes, the second after 90 ms and the third after 340 ms | Part [3](https://www.youtube.com/watch?v=PR5LkQugBE0&t=836s) |
| Heads moving | A burst of noise of about 0.1 s | Part [8](https://www.youtube.com/watch?v=9OQMhvArI9g&t=431s), and [Michele's Haunted Diablo Drive](https://www.youtube.com/watch?v=yLocGtRxhp8&t=1273s) |
| Stop | It loses 2.7 turns a second every second, measured from 25 to 12 | Part [18](https://www.youtube.com/watch?v=G_gKIvDgBHs&t=682s) |
| HyType in bold | Eight strikes a letter, 16 ms apart, and a letter every 141 ms | The [demonstration of Gypsy](https://archive.org/details/Xerox_PARC_Gypsy_Demonstration_Timothy_Mott_1975-06) that Timothy Mott gave at Xerox PARC in 1975, from 6:21 to 6:24 |
| Dover | Two knocks a sheet, 80 to 112 ms apart, up to 8 dB over the motors and the air from 1,500 to 5,000 Hz, and a sheet every 0.97 s | The same demonstration, from 7:24 to 7:31: not a Dover, but the laser printer that PARC had in 1975, made like the Dover from a Xerox 7000 copier |

The parts are those of the *Xerox Alto Restoration*, by Marc Verdiell ([CuriousMarc](https://www.youtube.com/@CuriousMarc)). His recordings and Xerox's film belong to their owners.

When the heads move in `heads-seek.m4a`, and how far, comes from [Interim](../README.md) as it boots an Alto: [`boot-seeks.txt`](program/boot-seeks.txt).

## What is approximate

- **The fans** have some of the sound of the room in them.
- **The air of the disk** is a mix: the platter, the fan on its spindle and its motor turn together, and could not be told apart.
- **How loud the disk is at each speed**: we take the square of its speed.
- **How loud a move of the heads is for its distance** is ours. A move of one track could not be heard over the rest.
- **That those bursts are the heads** is deduced, not proven: they sound while an Alto boots, and the first two come when Interim's heads move too, but the rest do not match one by one.
- **How long the disk stays too fast** as it starts is not known: the recording has a cut there.
- **The Dover** is made after its forerunner. Its motors run only for a job and stop some 7 seconds after it, as the [manual](http://www.bitsavers.org/pdf/xerox/dover/dover.pdf) says (page 148 of the file), though in the film the background goes on: some of it may be the room. What makes each of the two knocks, how fast the motors start and stop, and how loud it all was are not known.
- **The end of the stop**, below 12 turns a second, goes on at the same pace.

## What is not found

- The HyType typing a plain letter, moving its carriage or feeding its paper.
- A Dover itself, and the three fans that cool it between two jobs.
- The Trident drives.

## Making them

| Command | What it does |
|---|---|
| `./build-sounds.sh` | Makes the nine sounds again |
| `./test-sounds.sh` | Runs the tests of the program |

They need Python 3.13. The first time they download NumPy and PyAV.
