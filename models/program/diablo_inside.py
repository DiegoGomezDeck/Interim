import math

import measures as m
from parts import group, lettering, part
from shapes import (
    box,
    circle,
    cylinder,
    front_plate,
    frustum,
    merged,
    prism,
    rectangle,
    rounded_rectangle,
    side_plate,
    tube,
)

HALF = m.DIABLO_WIDTH / 2
BACK = -50 + m.DIABLO_DEPTH
LOW = m.DIABLO_BOTTOM
SPINDLE = (0, 146)
DECK = 452
PACK = 465


def inside(drive):
    body(group('Diablo body', drive))
    cartridge(group('Cartridge', drive))
    mechanism(group('Head positioner', drive))
    electronics(group('Diablo boards', drive))
    heat_sink(group('Diablo rear', drive))
    cover(group('Diablo cover', drive))


def body(whole):
    part(whole, 'Diablo base', box(-HALF, HALF, -44, BACK - 40, LOW, LOW + 6), 'ear metal', 1)
    for sign in (-1, 1):
        openings = [rounded_rectangle(120, 60, 6, 3, (y, LOW + 48)) for y in (60, 220, 380)]
        wall = side_plate(rectangle(-44, BACK - 40, LOW + 4, LOW + 96), -HALF, -HALF + 4, openings)
        part(whole, 'Diablo side', wall if sign < 0 else wall.mirrored(), 'ear metal')
        rail = box(-HALF, -HALF + 18, -20, BACK - 40, 528, 535)
        part(whole, 'Diablo top rail', rail if sign < 0 else rail.mirrored(), 'aluminium', 1)
        slide = box(-HALF - 11, -HALF - 1, -10, BACK, LOW + 30, LOW + 74)
        part(whole, 'Rack slide', slide if sign < 0 else slide.mirrored(), 'steel', 1.5)
        posts = [box(-HALF + 2, -HALF + 14, y, y + 12, LOW + 96, 528) for y in (-10, 250, BACK - 56)]
        post = merged(posts)
        part(whole, 'Diablo post', post if sign < 0 else post.mirrored(), 'aluminium', 0.8)
    for y in (40, 262):
        part(whole, 'Diablo crossbar', box(-HALF + 6, HALF - 6, y, y + 34, 530, 535.5), 'aluminium', 1.2)
    part(
        whole,
        'Diablo deck',
        prism(rectangle(-HALF + 6, HALF - 6, -40, 338), DECK - 34, DECK - 30, [circle(52, 40, SPINDLE)]),
        'panel black',
    )
    for sign in (-1, 1):
        ramp = [(-HALF + 8, 60), (-HALF + 70, 60), (-HALF + 24, 190), (-HALF + 120, 330), (-HALF + 8, 330)]
        guard = prism(ramp, DECK - 30, DECK + 42)
        part(whole, 'Dust cover', guard if sign < 0 else guard.mirrored(), 'panel black', 4)
    part(whole, 'Spindle motor', cylinder('z', (*SPINDLE, LOW + 8), 60, 62, 40), 'ear metal', 2)
    part(
        whole,
        'Spindle',
        frustum([(58, DECK - 30), (58, DECK - 6), (34, DECK - 4), (30, DECK + 8), (8, DECK + 10)], 40).moved(*SPINDLE),
        'steel',
    )
    part(whole, 'Drive belt pulley', cylinder('z', (150, 250, LOW + 10), 26, 40, 32), 'ear metal', 1)


def cartridge(whole):
    radius = m.CARTRIDGE_DIAMETER / 2
    at = (*SPINDLE, PACK)
    profile = [(radius - 3, 0), (radius, 3), (radius, 31), (radius - 3, 34), (radius - 8, 35)]
    shell = frustum(profile, 96).moved(*at)
    grip = prism(
        [(-62, -radius + 14), (62, -radius + 14), (50, -radius + 40), (-50, -radius + 40)], PACK + 27, PACK + 60
    ).moved(*SPINDLE)
    part(whole, 'Cartridge shell', shell, 'cartridge', carve=[grip], smooth=30)
    ridge = prism(
        [(-46, -radius + 48), (46, -radius + 48), (46, radius - 6), (-46, radius - 6)], PACK + 35, PACK + 37.5
    ).moved(*SPINDLE)
    part(whole, 'Cartridge ridge', ridge, 'cartridge', 1)
    x, y = SPINDLE
    lettering(whole, 'Cartridge name', 'MEMOREX', 'legend dark', 17, (x + 30, y - 70, PACK + 37.6), (0, 0, 90))
    label = front_plate(rounded_rectangle(150, 26, 1, 2, (0, PACK + 17)), -radius - 0.6, -radius + 9).moved(
        0, SPINDLE[1]
    )
    part(whole, 'Cartridge label', label, 'label')
    part(whole, 'Cartridge number', cylinder('y', (92, y - radius + 21, PACK + 17), 2, 9), 'wire red')
    part(whole, 'Platter', cylinder('z', (*SPINDLE, PACK - 5), 1.9, 178, 96), 'platter')
    part(whole, 'Platter hub', cylinder('z', (*SPINDLE, PACK - 7), 7, 84, 64), 'steel')


def mechanism(whole):
    y = 402
    part(whole, 'Positioner casting', box(-34, 34, y - 58, y + 50, LOW + 8, DECK + 14), 'aluminium', 4)
    part(whole, 'Positioner disc', cylinder('z', (0, y, DECK + 18), 9, 66, 56), 'dial', 2)
    ticks = [box(-0.3, 0.3, 52, 60, 0, 0.3).turned('z', 3.6 * i).moved(0, y, DECK + 27) for i in range(68)]
    part(whole, 'Positioner scale', merged(ticks), 'legend dark')
    for i in range(0, 200, 20):
        angle = math.radians(1.1 * i + 160)
        lettering(
            whole,
            'Positioner number',
            str(i),
            'legend dark',
            5,
            (46 * math.cos(angle), y + 46 * math.sin(angle), DECK + 27.1),
            (0, 0, 1.1 * i + 70),
        )
    part(
        whole,
        'Positioner plate',
        prism([(-66, y + 30), (64, y + 44), (30, y - 60), (-20, y - 40)], DECK + 34, DECK + 37),
        'zinc',
        1,
    )
    part(whole, 'Positioner nut', cylinder('z', (0, y, DECK + 27), 12, 17, 6), 'chip gold', 0.8)
    part(
        whole,
        'Positioner knob',
        prism(rounded_rectangle(24, 46, 11.9, 6, (4, y + 4)), DECK + 37, DECK + 50),
        'black',
        3,
    )
    for z in (DECK + 1, DECK + 14):
        arm = prism([(-16, y - 50), (16, y - 50), (7, y - 140), (-7, y - 140)], z, z + 3)
        part(whole, 'Head arm', arm, 'steel', 0.6)
        part(whole, 'Head', cylinder('z', (0, y - 134, z - 2), 7, 8), 'label')
    for x in (-24, 24):
        part(whole, 'Head rail', cylinder('y', (x, y - 130, DECK - 8), 180, 5), 'chrome')
    for i, paint in enumerate(('wire red', 'wire yellow', 'wire blue', 'wire white', 'wire orange')):
        run = tube(
            [
                (-20, y - 30, DECK + 20),
                (-60 - 5 * i, y - 10, DECK + 40),
                (-110 - 4 * i, y + 40, DECK + 10),
                (-150, y + 90, DECK - 30),
            ],
            1.3,
            6,
            6,
        )
        part(whole, 'Drive wire', run, paint, smooth=80)


def electronics(whole):
    back = BACK - 62
    part(whole, 'Drive motherboard', box(-HALF + 24, HALF - 24, back, back + 2, LOW + 14, 526), 'board green')
    lines = [box(-60 + 2.4 * i, -59 + 2.4 * i, back - 0.3, back, 500, 520) for i in range(50)]
    part(whole, 'Motherboard tracks', merged(lines), 'chip gold')
    for sign in (-1, 1):
        for k, x in enumerate((-200, -176, -152)):
            y0, y1 = 352, back - 4
            board = box(x, x + 1.6, y0, y1, LOW + 16, 528)
            pieces = [
                box(x + 1.6, x + 5.4, y0 + 10 + 22 * i, y0 + 17 + 22 * i, LOW + 26 + 25 * j, LOW + 45 + 25 * j)
                for i in range(5)
                for j in range(5)
            ]
            discs = [cylinder('x', (x + 1.6, y0 + 20 + 26 * i, 518), 7, 4, 10) for i in range(4)]
            for name, mesh, paint in (
                ('Drive board', board, 'board edge' if k == 1 else 'board green'),
                ('Drive board chips', merged(pieces), 'chip black'),
                ('Drive board transistors', merged(discs), 'steel' if k else 'wire red'),
            ):
                part(whole, name, mesh if sign < 0 else mesh.mirrored(), paint)
        clamp = merged(
            [
                box(-206, -142, 372, 380, 528, 531),
                box(-206, -142, back - 24, back - 16, 528, 531),
                box(-206, -200, 372, back - 16, 528, 531),
                box(-148, -142, 372, back - 16, 528, 531),
            ]
        )
        part(whole, 'Board clamp', clamp if sign < 0 else clamp.mirrored(), 'aluminium', 0.6)


def heat_sink(whole):
    part(whole, 'Heat sink plate', box(-HALF + 14, HALF - 14, BACK - 44, BACK - 38, LOW + 6, 520), 'panel black')
    fins = [
        box(x, x + 2.6, BACK - 38, BACK - 14, LOW + 8, 518)
        for x in range(-200, 201, 10)
        if not -30 < x < 4 and not 128 < x < 164
    ]
    part(whole, 'Heat sink fins', merged(fins), 'panel black')
    for x, z, high in ((-14, 470, 66), (146, 482, 74)):
        part(
            whole, 'Drive connector', box(x - 11, x + 11, BACK - 38, BACK - 10, z - high / 2, z + high / 2), 'steel', 1
        )
        pins = [
            cylinder('y', (x + 4.5 * i, BACK - 11, z - 20 + 4.4 * j), 5, 1.1, 8) for i in (-1, 0, 1) for j in range(10)
        ]
        part(whole, 'Drive connector pins', merged(pins), 'gold')


def cover(whole):
    top = merged([box(-HALF, HALF, 300, BACK, 536.5, 538.5)])
    part(whole, 'Drive cover top', top, 'olive', 0.5)
    part(whole, 'Drive cover rear', box(-HALF, HALF, BACK - 2, BACK, 520, 537), 'olive', 0.5)
    for sign in (-1, 1):
        strip = box(-HALF, -HALF + 14, BACK - 6, BACK, LOW + 40, 522)
        part(whole, 'Drive cover edge', strip if sign < 0 else strip.mirrored(), 'olive', 0.5)
    part(whole, 'Drive caution label', box(-40, 20, BACK, BACK + 0.3, 524, 534), 'label')
    lettering(
        whole,
        'Drive caution',
        'CAUTION - DO NOT CONNECT OR\nDISCONNECT ANY PLUG\nWHEN POWER SUPPLY IS ON.',
        'legend dark',
        2.2,
        (-10, BACK + 0.35, 529),
        (90, 0, 180),
    )
