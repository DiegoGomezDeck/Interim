# Models

## The Xerox Alto II

![The Alto II of the model, closed, and open with its drive and its card cage drawn out](alto-ii.png)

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

## Building them

The program is the original, and the Blender files come out of it: a change made by hand in them is lost the next time.

| Command | What it does |
|---|---|
| `./build-models.sh` | Builds both Blender files, and leaves each one as USDZ (Mac, iPad and iPhone) and as GLB (the web and most 3D programs) in `build/models/` |
| `./test-models.sh` | Runs the tests of the program |

They need Python 3.13, and not Blender: the first time they download Blender's library for Python, from 250 to 430 MB. It does not exist for Macs with Intel.

The main measures are in [`measures.py`](program/measures.py), the colors in [`palette.py`](program/palette.py) and the chips of each card in [`card-layouts.json`](program/card-layouts.json).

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
