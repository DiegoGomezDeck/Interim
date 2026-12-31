# Models

## The Xerox Alto II

[![The Alto II of the model, closed, and open with its drive and its card cage drawn out](alto-ii.png)](https://diegogomezdeck.github.io/Interim/alto-3d/)

**[Turn it in your browser](https://diegogomezdeck.github.io/Interim/alto-3d/)**: about 10 MB, with textures or in plain colors.

A model to scale of a real Alto II, outside and inside: the cabinet with its Diablo 31 drive, the monitor and its base, the keyboard, the mouse and the keyset; and, within, the card cage, the backplane, the power supplies and the tube.
Every part has its own name. The mouse and the keyset stand on the cabinet, in front of the keyboard.

| File | Size | What it is |
|---|---|---|
| [`alto-ii-textures.blend`](alto-ii-textures.blend) | 12 MB | With textures |
| [`alto-ii-colors.blend`](alto-ii-colors.blend) | 7 MB | One plain color for each part, kept in the vertices |
| [`program`](program) | | The Python program that builds both |

Both open in [Blender](https://www.blender.org) 5.3. To download one, open it here and press "Download raw file".

The textures are drawn by the program: the paint, the metal, the wear and the boards imitate those of real Altos, and copy no photo. The screen shows Smalltalk-76 running in
[Interim](../README.md): as the [screenshots](../resources/screenshots/README.md), it belongs to its owners, and Interim's license does not cover it.

## The Diablo HyType I printer

[![The HyType I without its cover, with a sheet in its platen, and with its cover](hytype.png)](https://diegogomezdeck.github.io/Interim/alto-3d/#hytype)

**[Turn it in your browser](https://diegogomezdeck.github.io/Interim/alto-3d/#hytype)**.

The daisy wheel printer of the Alto, on which Gypsy printed: Diablo's model 1200, to scale, with and without its cover.

| File | Size | What it is |
|---|---|---|
| [`hytype-textures.blend`](hytype-textures.blend) | 1 MB | With textures |
| [`hytype-colors.blend`](hytype-colors.blend) | 1 MB | One plain color for each part, kept in the vertices |

It moves. With the Blender file open, [`hytype_motion.py`](program/hytype_motion.py) takes the carriage to a column, turns the print wheel one petal at a time, strikes with the hammer and feeds the paper, which turns the platen. The front of the sheet is a picture, `hytype-page`: change it to print on it.

The measures are those of Diablo's *Model 1200 HyType I Printer Maintenance Manual* (82003, November 1974):

| Measure | Inches | Where |
|---|---|---|
| Printer: width between its knobs, depth | 23.162, 13.276 | Figure 2-1 |
| Cover: width, depth, height | 23.220, 15.578, 7.784 | Figure 2-2, the short cover |
| Line, step of the carriage, step of the paper | 13.2, 1/60, 1/48 | Table 1-1 |
| Petals of the print wheel | 96 | Table 1-1 |

- **Measured on the drawings of figure 2-1**, with an error of about 1 mm: the side frames, the platen, the knobs, the gears, the pulleys, the paper bail and the size of the wheel.
- **By eye, on the photos of the manual:** the carriage, the hammer, the ribbon cartridge, the mechanical stops and the motors.
- **From Diablo's color brochure of 1973** (Computer History Museum, 102646256): the main colors, the plates over the logic boards and the badge. They are read by eye on a scan: expect small differences of tone.
- **Guessed:** the green of the logic boards, the components of the boards, the fins of the heat sink, the way the paper rises behind the bail, and which letter is on which petal, which the model leaves out. That the Alto's printer had this cover is not known either.

## The Dover printer

[![The Dover from its paper feeder, at the right, and from its receiving tray, at the left, with a sheet coming out](dover.png)](https://diegogomezdeck.github.io/Interim/alto-3d/#dover)

**[Turn it in your browser](https://diegogomezdeck.github.io/Interim/alto-3d/#dover)**.

The laser printer that the Altos shared over the Ethernet, to scale, from outside: Xerox built it on the mechanism of its 7000 copier.

| File | Size | What it is |
|---|---|---|
| [`dover-textures.blend`](dover-textures.blend) | 0.5 MB | With textures |
| [`dover-colors.blend`](dover-colors.blend) | 0.4 MB | One plain color for each part, kept in the vertices |

It moves. With the Blender file open, [`dover_motion.py`](program/dover_motion.py) takes a sheet out of the left end and drops it in the tray, piles up the delivered ones and lifts the paper of the feeder as it is used. The page is a picture, `dover-page`: change it to print on it.

- **Published:** 68 inches wide, 31 7/8 deep and 41 1/2 high, in the Computer History Museum, catalog number X750.86.
- **Measured on Xerox's assembly drawing 216600**, on the scale of its one legible dimension: the main cabinet, the plinth, the top covers and the control hood.
- **From the manual of the Xerox 7000:** the paper enters at the right and comes out at the left, the feeder holds 2,000 sheets, for paper of up to 14 inches, and the rear doors have vents.
- **The receiving tray, on the figures of that manual** (2-111 and 3-234 to 3-236 of 600P81587 and 600P81722): its panels with a rim, the bottom that slopes 34 degrees down to the front and stands 3/8 of an inch over their edge, the lip with a notch for the hand, and room for 14 inches.
- **Worked out on a photo of MIT's Dover** (Computer History Museum, 102803906): the paper feeder, the frame of the doors, the control panel and the colors.
- **By eye:** the height at which the receiving tray hangs, as no photo of it on a Dover was found; the depth at which the wheels stand; the vents; and the lamps of the panel. The model takes the 68 inches to include the feeder and the tray, which gives the tray its depth.
- **Left out:** the inside.

## Building them

The program is the original, and the Blender files come out of it: a change made by hand in them is lost the next time.

| Command | What it does |
|---|---|
| `./build-models.sh` | Builds the six Blender files, and leaves each one as USDZ (Mac, iPad and iPhone) and as GLB (the web and most 3D programs) in `build/models/` |
| `./build-alto-viewer.sh` | Makes the page that shows the models in a browser, in `build/sites/alto-3d/`: the Blender files of this folder as GLB, compressed, with [`viewer/index.html`](viewer/index.html) and Google's [model-viewer](https://modelviewer.dev), which it downloads |
| `./test-models.sh` | Runs the tests of the program |

They need Python 3.13, and not Blender: the first time they download Blender's library for Python, from 250 to 430 MB. It does not exist for Macs with Intel.

The main measures are in [`measures.py`](program/measures.py), the colors in [`palette.py`](program/palette.py) and the chips of each card in [`card-layouts.json`](program/card-layouts.json).

To see that page on your computer: `python3 -m http.server --directory build/sites`, and open <http://localhost:8000/alto-3d/>.

GitHub makes and publishes it again after each change of the model: [`pages.yml`](../.github/workflows/pages.yml) publishes the whole of `build/sites/`, where each page has its folder. A new page is one more step there.

## Measures

In millimeters: width, height and depth. One unit of the files is one meter.

| Part | Size | Source |
|---|---|---|
| Cabinet | 508 x 549 x 711 | Computer History Museum, catalog number 102646994 |
| Base of the monitor | 470 wide, 432 deep | Computer History Museum, catalog number 102646993 |
| Keyboard | 425 wide, 177 deep | Science Museum Group, object co8430453 |
| Keyset | 140 x 38 x 146 | Science Museum Group, object co8430452 |
| Mouse | 51 x 41 x 76 | Science Museum Group, object co8430456 |
| Diablo 31 | 444.5 x 175 x 581 | Diablo Series 30 Product Description, 81502A |
| Frame of the monitor, grille, front of the drive, wheels | | Worked out on four photos at once, with a mean error of 3 mm |

## What is estimated

- Where the mouse and the keyset plug in is a guess: at the back of the monitor's base.
- The keyboard and the monitor stand 45 mm further back than in the photos, to leave room for the keyset.
- The inside was measured by eye on photos of the restored Alto of Y Combinator. Expect errors of 1 or 2 cm.
- Which card goes in which slot is not researched. The wires, the small components and the numbers on the chips are only indicative.
- The Alto is a mix of several machines: no single one looks exactly like this.
