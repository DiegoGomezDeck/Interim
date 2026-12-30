import math

import measures as m
from parts import group, part
from shapes import (
    bowed_rectangle,
    box,
    circle,
    cylinder,
    front_plate,
    frustum,
    loft,
    merged,
    rectangle,
    side_plate,
    tube,
)

AXIS = m.RASTER_BOTTOM + m.RASTER_HEIGHT / 2


def monitor_inside(whole):
    tube_glass(group('Cathode ray tube', whole))
    frame(group('Monitor frame', whole))
    parts(group('Monitor electronics', whole))


def tube_glass(whole):
    sections = []
    for y, wide, high, radius in (
        (62, 232, 300, 16),
        (78, 236, 304, 24),
        (104, 232, 298, 30),
        (140, 200, 256, 40),
        (178, 146, 186, 50),
        (206, 92, 112, 44),
        (222, 52, 56, 25),
        (230, 38, 38, 18.5),
        (352, 37, 37, 18),
    ):
        sections.append([(x, y, AXIS + z) for x, z in bowed_rectangle(wide, high, radius, 0, 0)])
    part(whole, 'Tube funnel', loft(sections), 'panel black', smooth=60)
    part(
        whole,
        'Tube clamp',
        front_plate(bowed_rectangle(250, 318, 16, 0, 0), 70, 73, [bowed_rectangle(238, 306, 24, 0, 0)]).moved(
            0, 0, AXIS
        ),
        'steel',
    )
    part(whole, 'Anode cap', cylinder('x', (-1, 0, 0), 9, 21, 28).turned('z', 40).moved(76, 160, AXIS + 24), 'anode', 2)
    part(
        whole,
        'Anode wire',
        tube([(84, 166, AXIS + 26), (112, 196, AXIS + 48), (92, 240, AXIS + 40), (66, 268, AXIS + 6)], 3.4, 10, 8),
        'wire red',
        smooth=80,
    )
    part(
        whole, 'Yoke coil', frustum([(48, 0), (40, 18), (27, 40)], 32).turned('x', -90).moved(0, 208, AXIS), 'wire red'
    )
    part(
        whole,
        'Yoke collar',
        merged([cylinder('y', (0, y, AXIS), 6, r, 36) for y, r in ((204, 54), (250, 36))]),
        'cartridge',
        1,
    )
    part(whole, 'Tube socket', cylinder('y', (0, 350, AXIS), 12, 22), 'black', 1)


def frame(whole):
    path = [(62, 14), (62, 20), (330, 92), (330, 316), (66, 352), (66, 358), (336, 322), (336, 86)]
    for x in (-104, 100):
        part(whole, 'Frame arm', side_plate(path, x, x + 4), 'aluminium', 0.5)
    part(whole, 'Frame plate', box(-104, 104, 90, 330, 0, 3).turned('x', 14.5, (0, 90, 0)).moved(0, 0, 24), 'aluminium')


def parts(whole):
    neck = circle(26, 32, (0, AXIS))
    part(whole, 'Monitor board', front_plate(rectangle(-98, 98, 118, 300), 318, 320, [neck]), 'board green')
    for i in range(24):
        x, z = -86 + 34 * (i % 6), 132 + 42 * (i // 6)
        if math.hypot(x, z - AXIS) < 36:
            continue
        paint = ('wire blue', 'chip black', 'chip gold', 'wire orange')[i % 4]
        part(whole, 'Monitor component', cylinder('y', (x, 304, z), 14, 4 + i % 3 * 2, 14), paint, 0.5)
    for x, z in ((-62, 92), (56, 300)):
        core = box(x - 32, x + 32, 226, 262, z - 28, z + 28)
        part(whole, 'Transformer core', core, 'chip gold', 1)
        part(whole, 'Transformer coil', box(x - 20, x + 20, 214, 274, z - 18, z + 18), 'copper', 5)
    part(whole, 'Capacitor', cylinder('z', (70, 296, 100), 74, 13), 'cartridge', 1)
    part(whole, 'Transistor plate', box(-101, -98, 170, 262, 190, 250), 'panel black')
    part(whole, 'Transistor', cylinder('x', (-98, 216, 220), 10, 13), 'steel', 1.5)
    for i, paint in enumerate(('wire yellow', 'wire blue', 'wire orange', 'wire red')):
        run = tube(
            [
                (-60 + 8 * i, 262, 104),
                (-80 + 10 * i, 286, 150 + 10 * i),
                (-50 + 6 * i, 300, 210),
                (-20 + 14 * i, 316, 250),
            ],
            1.5,
            6,
            6,
        )
        part(whole, 'Monitor wire', run, paint, smooth=80)


def base_inside(whole):
    z = 34
    part(whole, 'Display board', box(-150, 60, 190, 385, z, z + 1.6), 'board green')
    chips = [box(x, x + 20, y, y + 8, z + 1.6, z + 9) for x in range(-140, 40, 30) for y in range(200, 375, 19)]
    part(whole, 'Display board chips', merged(chips), 'chip black')
    sockets = [
        box(x - 1, x + 21, y - 1, y + 9, z + 1.6, z + 5) for x in range(-140, 40, 30) for y in range(200, 375, 19)
    ]
    part(whole, 'Display board sockets', merged(sockets), 'socket green')
    part(whole, 'Base transformer', box(90, 146, 300, 370, 24, 80), 'chip gold', 2)
    part(whole, 'Base bracket', box(-170, 170, 186, 402, 22, 24), 'aluminium')
    for i in range(3):
        run = tube(
            [
                (-20 + 20 * i, 380, 60),
                (-24 + 24 * i, 325, 82),
                (-12 + 12 * i, 301, 108),
                (-12 + 12 * i, 285, 129),
                (-12 + 12 * i, 268, 140),
            ],
            3,
            8,
            6,
        )
        part(whole, 'Monitor cable', run, 'wire blue' if i else 'rubber', smooth=80)
