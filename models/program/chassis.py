from collections import defaultdict

import numpy as np

from parts import Picture, group, left_picture, lettering, part
from shapes import (
    box,
    circle,
    cylinder,
    front_plate,
    grid_holes,
    loft,
    merged,
    prism,
    rectangle,
    rounded_rectangle,
    spline,
    tube,
)

LEFT, RIGHT = -147, 105
CARD_LONG, CARD_WIDE = 250, 168
CARD_X, CARD_Y = -20, 148
SLOT_PITCH = 12.7
TOP, LOW = 336, 18
SIDES = 222
SLOTS = {
    1: 'board-disk-controller',
    2: 'board-cram',
    3: 'board-cram',
    4: 'board-cram',
    6: 'board-cram',
    7: 'board-disk-interface',
    9: 'board-trident',
    11: 'board-control',
    12: 'board-disk-interface',
    13: 'board-cram',
    14: 'board-disk-controller',
    15: 'board-trident',
}


def chassis(parent, card_layouts):
    whole = group('Chassis', parent)
    frame(group('Chassis frame', whole))
    fans(group('Fans', whole))
    for slot, name in SLOTS.items():
        card(group(f'Card {slot}', whole), slot, name, card_layouts[name])
    backplane(group('Backplane', whole))
    ribbons(group('Ribbon cables', whole))
    supplies(group('Power supplies', whole))
    connector_panel(group('Connector panel', whole))
    return whole


def slot_height(slot):
    return TOP - 14 - slot * SLOT_PITCH


def frame(whole):
    part(whole, 'Chassis bottom', box(-SIDES, SIDES, 2, 690, LOW - 3, LOW), 'zinc', 0.6)
    part(whole, 'Cage top', box(LEFT - 14, RIGHT + 8, 2, 262, TOP - 2, TOP), 'zinc', 0.6)
    part(whole, 'Cage fan wall left', box(LEFT - 12, LEFT - 10, 2, 56, LOW, TOP - 2), 'zinc')
    part(whole, 'Cage fan wall right', box(RIGHT + 4, RIGHT + 6, 2, 56, LOW, TOP - 2), 'zinc')
    for y in (58, 236):
        guide = box(RIGHT - 8, RIGHT + 6, y, y + 4, LOW, TOP - 2)
        part(whole, 'Card guide', guide, 'zinc', 0.5)
    for slot in range(1, 22):
        z = slot_height(slot)
        part(
            whole,
            'Card rails',
            merged([box(LEFT + 4, RIGHT - 8, y, y + 4, z - 2, z + 2) for y in (61, 231)]),
            'chip black',
        )
        lettering(whole, 'Slot number', str(slot), 'legend dark', 5, (RIGHT + 6.1, 238, z), (90, 0, 90))
    slots = [rounded_rectangle(92, 5, 2.4, 3, (x, slot_height(i) - 5)) for x in (-74, 32) for i in range(1, 22)]
    part(whole, 'Cage rear vents', front_plate(rectangle(LEFT, RIGHT, LOW, TOP - 2), 258, 260, slots), 'zinc')
    for sign in (-1, 1):
        angle = [(0, 0), (34, 0), (34, 2), (2, 2), (2, 24), (0, 24)]
        shape = prism(angle, LOW, TOP - 8).moved(-SIDES, 4)
        part(whole, 'Chassis bracket', shape if sign < 0 else shape.mirrored(), 'zinc', 0.4)
        rail = box(-SIDES, -SIDES + 2, 330, 690, LOW, LOW + 40)
        part(whole, 'Chassis side', rail if sign < 0 else rail.mirrored(), 'zinc')
    part(whole, 'Chassis crossbar', box(-SIDES, SIDES, 676, 690, 312, 330), 'zinc', 1.5)
    for x in (-SIDES + 6, SIDES - 6):
        part(whole, 'Chassis post', box(x - 6, x + 6, 678, 690, LOW, 312), 'zinc', 1)
    part(
        whole,
        'Air filter',
        front_plate(
            rectangle(LEFT - 9, RIGHT + 3, LOW + 2, TOP - 4),
            0,
            1.2,
            [
                rounded_rectangle(4.6, 4.6, 0.8, 1, (x, z))
                for x in (-141.9 + 6.2 * i for i in range(40))
                for z in (25.1 + 6.2 * j for j in range(50))
            ],
        ),
        'filter',
    )
    for x, y, wide, text in ((-60, 60, 96, 'WARNING!'), (-60, 200, 96, 'WARNING!')):
        part(whole, 'Warning label', box(x, x + wide, y, y + 28, TOP, TOP + 0.3), 'label')
        lettering(whole, 'Warning text', text, 'wire red', 11, (x + wide / 2, y + 17, TOP + 0.35))
        lettering(
            whole,
            'Warning text small',
            'TURN OFF POWER BEFORE REMOVING PC BOARDS',
            'wire red',
            3,
            (x + wide / 2, y + 6, TOP + 0.35),
        )


def fans(whole):
    for x in (-81, 39):
        for z in (100, 222):
            fan(whole, x, z)


def fan(whole, x, z):
    part(
        whole,
        'Fan frame',
        front_plate(rounded_rectangle(119, 119, 6, 3, (x, z)), 8, 46, [circle(56, 40, (x, z))]),
        'fan black',
    )
    blades = []
    for i in range(5):
        blade = prism([(18, -12), (54, -20), (55, 14), (19, 10)], -1, 1).turned('x', 24).turned('z', 72 * i)
        blades.append(blade)
    part(whole, 'Fan blades', merged(blades).mapped(lambda p: (p[0] + x, 28 - p[2], p[1] + z)), 'fan black')
    part(whole, 'Fan hub', cylinder('y', (x, 10, z), 34, 22, 32), 'fan green', 1)
    spokes = [box(x - 1.5, x + 1.5, 8, 10, z + 20, z + 57).turned('y', 90 * i + 45, (x, 0, z)) for i in range(4)]
    part(whole, 'Fan spokes', merged(spokes), 'fan black')


def card(whole, slot, name, layout):
    z = slot_height(slot)
    x0, x1, y0, y1 = CARD_X - CARD_LONG / 2, CARD_X + CARD_LONG / 2, CARD_Y - CARD_WIDE / 2, CARD_Y + CARD_WIDE / 2
    picture = Picture(name, (x1, y1, z), (-CARD_LONG, 0, 0), (0, -CARD_WIDE, 0))
    part(whole, 'Card board', box(x0, x1, y0, y1, z - 0.8, z + 0.8), 'board green', pictures=[picture])
    part(whole, 'Card edge', box(x0 - 9.2, x0, y0 + 9, y1 - 9, z - 0.5, z + 0.5), 'board edge')
    fingers = [box(x0 - 9, x0 + 1, y, y + 2, z - 0.7, z + 0.7) for y in [y0 + 11 + 3.2 * i for i in range(46)]]
    part(whole, 'Card fingers', merged(fingers), 'gold')
    for paint, meshes in chips(layout, x1, y1, z).items():
        pictures = [picture] if paint in ('chip black', 'label') else ()
        part(whole, 'Card ' + paint, merged(meshes), paint, pictures=pictures)
    for sign, y in ((1, y0 + 10), (-1, y1 - 10)):
        ejector(whole, x1, y, z, sign)


def chips(layout, right, back, z):
    meshes = defaultdict(list)
    for from_right, from_back, length, socket, body in layout:
        x, y, half = right - from_right, back - from_back, length / 2
        meshes[socket].append(box(x - half - 0.8, x + half + 0.8, y - 4.8, y + 4.8, z + 0.8, z + 4.4))
        meshes[body].append(box(x - half, x + half, y - 3.2, y + 3.2, z + 4.4, z + 7.6))
        meshes['steel'] += chip_legs(x, y, z, half)
    return meshes


def chip_legs(x, y, z, half):
    along = [side * (half - 1.8 - 2.54 * i) for side in (1, -1) for i in range(4)]
    return [
        box(x + a - 0.3, x + a + 0.3, y + side * 3.7 - 0.3, y + side * 3.7 + 0.3, z + 4.2, z + 6)
        for a in along
        for side in (1, -1)
    ]


def ejector(whole, x, y, z, sign):
    shape = [(-6, -5), (4, -5), (16, 3), (30, 5), (30, 8), (14, 7), (4, 4), (-6, 5)]
    part(whole, 'Card ejector', prism([(x + a, y + sign * b) for a, b in shape], z + 1, z + 3), 'chip gold', 0.4)
    part(whole, 'Card ejector pin', cylinder('z', (x, y, z), 4, 2), 'steel')


def backplane(whole):
    x = LEFT - 2
    picture = left_picture('backplane', 60, 240, 30, 322)
    part(whole, 'Backplane plate', box(x - 3, x, 60, 240, 30, 322), 'aluminium', pictures=[picture])
    sockets = [box(x, x + 9, 66, 230, slot_height(s) - 4.5, slot_height(s) + 4.5) for s in range(1, 22)]
    part(whole, 'Backplane sockets', merged(sockets), 'chip black', 0.5)
    pins = [
        box(x - 13, x - 3, 78 + 3.96 * i, 78.7 + 3.96 * i, slot_height(s) + side - 0.35, slot_height(s) + side + 0.35)
        for s in range(1, 22)
        for side in (-2.5, 2.5)
        for i in range(34)
    ]
    part(whole, 'Backplane pins', merged(pins), 'gold')
    wires = {'wire blue': [], 'wire red': [], 'wire yellow': []}
    for i in range(110):
        a, b = 1 + (i * 7) % 21, 1 + (i * 11 + 5) % 21
        y, y2 = 80 + 3.96 * ((i * 13) % 34), 80 + 3.96 * ((i * 17 + 9) % 34)
        paint = 'wire red' if i % 7 == 0 else 'wire yellow' if i % 23 == 0 else 'wire blue'
        wires[paint].append(
            tube(
                [
                    (x - 8, y, slot_height(a)),
                    (x - 12, (y + y2) / 2, (slot_height(a) + slot_height(b)) / 2),
                    (x - 8, y2, slot_height(b)),
                ],
                0.4,
                4,
                3,
            )
        )
    for paint, runs in wires.items():
        part(whole, 'Backplane ' + paint, merged(runs), paint, smooth=80)
    for i in range(5):
        part(whole, 'Backplane light', cylinder('x', (x - 9, 210 - i * 26, 316), 6, 2.4, 12), 'wire red')
    for i in range(6):
        z = 290 - 42 * i
        run = tube(
            [(x - 6, 232, z), (x - 26, 250, z + 8), (x - 30 - 2 * i, 290, z - 14), (-160 - 4 * i, 320, 262 - 24 * i)],
            3,
            8,
            5,
        )
        part(whole, 'Power wire', run, 'wire orange' if i % 2 else 'wire red', smooth=80)
    part(whole, 'Orbit label', box(LEFT - 14.4, LEFT - 14, 90, 190, TOP - 12, TOP - 2), 'label')
    lettering(whole, 'Orbit text', 'ORBIT BACKPLANE', 'legend dark', 7, (LEFT - 14.5, 140, TOP - 7), (90, 0, -90))


def ribbons(whole):
    for k, (slot, reach) in enumerate(((14, 58), (15, 78), (13, 66))):
        z0, z1 = slot_height(slot) + 2, LOW + 26 + 10 * k
        path = [
            (RIGHT + 2, z0),
            (RIGHT + reach * 0.7, z0 + 6),
            (RIGHT + reach, (z0 + z1) / 2),
            (RIGHT + reach * 0.6, z1 + 8),
            (RIGHT + 10, z1),
        ]
        ribbon(whole, path, 96 + 24 * k, 62)


def ribbon(whole, path, y, wide):
    line = spline([np.array([a, b], float) for a, b in path], 8)
    ahead = np.gradient(np.array(line), axis=0)
    aside = np.stack([-ahead[:, 1], ahead[:, 0]], 1) / np.linalg.norm(ahead, axis=1)[:, None]
    outline = [tuple(p) for p in line] + [tuple(p) for p in (line + 1.1 * aside)[::-1]]
    sections = [[(x, y + j * wide, z) for x, z in outline] for j in (0, 1)]
    part(whole, 'Ribbon cable', loft(sections), 'ribbon', smooth=80)
    end = line[-1]
    part(
        whole,
        'Ribbon connector end',
        box(end[0] - 8, end[0] + 4, y - 2, y + wide + 2, end[1] - 4, end[1] + 5),
        'ribbon',
        0.6,
    )
    part(
        whole,
        'Ribbon connector',
        box(RIGHT - 8, RIGHT + 6, y - 2, y + wide + 2, line[0][1] - 3, line[0][1] + 6),
        'ribbon',
        0.6,
    )


def supplies(whole):
    for i in range(3):
        y0 = 322 + i * 118
        body = box(72, 214, y0, y0 + 112, LOW + 104, 304)
        part(whole, 'Power supply', body, 'power blue', 1.5, segments=1)
        part(whole, 'Power supply top', box(84, 202, y0 + 8, y0 + 104, 304, 306), 'power blue', 0.5)
        terminals(whole, 90, 168, y0 + 40, 306, 5)
    holes = grid_holes(12, 14, 10, 10, 6.6, 6.6, (143, 214), 0.8)
    part(whole, 'Power supply grille', front_plate(rectangle(73, 213, LOW + 106, 302), 670.5, 672, holes), 'power blue')
    part(whole, 'Power supply dark', box(76, 210, 669.8, 670.4, LOW + 108, 300), 'void')
    part(whole, 'Power supply label', box(118, 172, 671.8, 672.4, 130, 150), 'panel black')
    part(whole, 'Main supply', box(-214, -146, 306, 670, LOW + 104, 304), 'power blue', 1.5, segments=1)
    slots = grid_holes(5, 6, 10, 26, 4, 20, (-180, 214), 1.9)
    part(
        whole, 'Main supply grille', front_plate(rectangle(-213, -147, LOW + 106, 302), 670.5, 672, slots), 'power blue'
    )
    part(whole, 'Main supply dark', box(-211, -149, 669.8, 670.4, LOW + 108, 300), 'void')
    terminals(whole, -196, -176, 330, 304, 14, along='y', pitch=20)
    for i, paint in enumerate(('wire red', 'wire orange', 'wire yellow', 'wire white', 'wire blue')):
        run = tube(
            [
                (100 + 14 * i, 360, 312),
                (60 - 6 * i, 400 + 20 * i, 322),
                (20, 430 + 20 * i, 200),
                (-10 + 8 * i, 400, 60),
                (-20, 300, 40 + 6 * i),
            ],
            1.6,
            6,
            5,
        )
        part(whole, 'Supply wire', run, paint, smooth=80)


def terminals(whole, x0, x1, y, z, count, along='x', pitch=15):
    if along == 'x':
        part(whole, 'Terminal strip', box(x0, x0 + count * pitch, y, y + 18, z, z + 8), 'chip black', 0.5)
        screws = [cylinder('z', (x0 + pitch * (i + 0.5), y + 9, z + 6), 5, 3.4, 12) for i in range(count)]
    else:
        part(whole, 'Terminal strip', box(x0, x1, y, y + count * pitch, z, z + 8), 'chip black', 0.5)
        screws = [cylinder('z', ((x0 + x1) / 2, y + pitch * (i + 0.5), z + 6), 5, 3.4, 12) for i in range(count)]
    part(whole, 'Terminal screws', merged(screws), 'steel')


def connector_panel(whole):
    y, low, high = 694, LOW, 122
    part(whole, 'Connector plate', box(-SIDES - 6, SIDES + 6, y - 2, y, low, high), 'zinc')
    names = (
        ('J1', 'ETHERNET', 97.6, 'steel'),
        ('J2', 'DISPLAY', 87.1, 'steel'),
        ('J3', 'HY TYPE', 77.2, 'steel'),
        ('J4', 'EX REG', 68.6, 'steel'),
        ('J5', 'KEYBD', 57, 'socket red'),
    )
    for number, text, z, paint in names:
        plug(whole, -27, z, paint, 41 if paint == 'steel' else 47)
        lettering(whole, number, f'{number}  {text}', 'legend dark', 4.4, (-58, y + 0.2, z), (90, 0, 180), align='LEFT')
    for number, text, z, paint in (('J6', 'TRICON RADIAL', 72, 'steel'), ('J7', 'TRICON BUSSED', 58, 'socket red')):
        plug(whole, 42, z, paint, 41 if paint == 'steel' else 56)
        lettering(whole, number, f'{number}  {text}', 'legend dark', 4.4, (80, y + 0.2, z), (90, 0, 180), align='RIGHT')
    part(whole, 'Assembly label', box(130, 190, y, y + 0.4, 40, 60), 'label')
    for x in (-SIDES + 6, SIDES - 6):
        for z in (36, 104):
            part(whole, 'Connector plate screw', cylinder('y', (x, y - 0.5, z), 3, 4.4), 'steel')


def plug(whole, x, z, paint, wide):
    y = 694
    part(whole, 'Plug shell', front_plate(rounded_rectangle(wide, 8.4, 2, 3, (x, z)), y, y + 6), 'steel', 0.4)
    holes = grid_holes(13, 2, (wide - 7) / 13, 2.8, 1.2, 1.2, (x, z))
    part(
        whole,
        'Plug face',
        front_plate(rounded_rectangle(wide - 2, 6.6, 1.6, 3, (x, z)), y + 5.8, y + 6.4, holes),
        'label' if paint == 'steel' else paint,
    )
    for side in (-1, 1):
        part(whole, 'Plug nut', cylinder('y', (x + side * (wide / 2 + 4), y, z), 4, 2.6, 6), 'steel')
