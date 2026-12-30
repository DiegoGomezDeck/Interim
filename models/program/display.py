import math

import display_inside
import measures as m
from parts import Picture, front_picture, group, lettering, only_plain, part, rear_picture
from shapes import (
    Mesh,
    bowed_rectangle,
    box,
    cylinder,
    front_plate,
    frustum,
    grid_holes,
    loft,
    patch_grid,
    prism,
    rectangle,
    side_plate,
)

REAR_TOP = 408


def deck_height(y):
    return m.BASE_TIP_TOP + m.BASE_SLOPE * y


def half_width(y):
    return m.BASE_WIDTH / 2 - (m.BASE_WIDTH - m.BASE_REAR_WIDTH) / 2 * (max(y, 0) / m.BASE_DEPTH) ** 1.6


def footprint(inset=0, start=0, end=m.BASE_DEPTH):
    sides = [start + (end - start) * i / 16 for i in range(17)]
    return [(half_width(y) - inset, y) for y in sides] + [(inset - half_width(y), y) for y in reversed(sides)]


def under_deck(outline, low, below):
    lean = REAR_TOP / m.BASE_DEPTH
    solid = prism(outline, 0, 1)
    return solid.mapped(lambda p: (p[0], p[1] * lean, deck_height(p[1] * lean) - below) if p[2] else (p[0], p[1], low))


def base(parent, at):
    whole = group('Monitor base', parent, at)
    deep, low = m.BASE_DEPTH, m.BASE_BOTTOM
    front, back, cut = m.BASE_CUTOUT_WIDTH / 2, m.BASE_CUTOUT_BACK_WIDTH / 2, m.BASE_CUTOUT_DEPTH
    cutout = prism([(-front, -20), (front, -20), (front, 0), (back, cut), (-back, cut), (-front, 0)], -20, 200)
    hollow = under_deck(footprint(9, cut - 2, deep + 30), low - 20, 7)
    part(
        whole,
        'Base shell',
        under_deck(footprint(), low, 0),
        'cream',
        6,
        carve=[cutout, hollow, prism(crescent(), 60, 200)],
        segments=3,
    )
    rear(group('Base rear panel', whole), deep, m.BASE_REAR_WIDTH / 2)
    for x, y in ((226, 34), (-226, 34), (170, deep - 60), (-170, deep - 60)):
        half = 5 if y < 40 else 8
        part(whole, 'Base foot', box(x - half, x + half, y - 9, y + 9, 0, low + 2), 'rubber', 0.8)
    logo(whole)
    pedestal(whole)
    display_inside.base_inside(group('Base inside', whole))
    return whole


def pivot():
    y = m.MONITOR_FRONT_Y + 194
    return y, deck_height(y)


def crescent():
    y = pivot()[0]
    arc = [math.radians(a) for a in range(25, 156, 10)]
    return [(78 * math.cos(a), y + 78 * math.sin(a)) for a in arc] + [
        (64 * math.cos(a), y + 64 * math.sin(a)) for a in reversed(arc)
    ]


def pedestal(whole):
    y, z = pivot()
    part(
        whole,
        'Pedestal',
        frustum([(40, z - 12), (41, z), (45, z + 6), (50, z + 15), (51, z + 22), (51, z + 34)], 48).moved(0, y),
        'pedestal',
    )


def logo(whole):
    slope = math.degrees(math.atan(m.BASE_SLOPE))
    x, y = 182, m.BASE_CUTOUT_DEPTH + 14
    plate = box(-14, 14, -5, 5, 0, 1.4).turned('x', slope).moved(x, y, deck_height(y))
    up = (0, 10 * math.cos(math.radians(slope)), 10 * math.sin(math.radians(slope)))
    origin = (x - 14, y - up[1] / 2, deck_height(y) + 1.4 - up[2] / 2)
    name = (x, y - 1.5 * math.sin(math.radians(slope)), deck_height(y) + 1.5)
    only_plain(lettering(whole, 'Xerox name', 'XEROX', 'badge metal', 6.4, name, (slope, 0, 0)))
    part(whole, 'Xerox badge', plate, 'badge', 0.25, [Picture('xerox-badge', origin, (28, 0, 0), up)])


def rear(whole, deep, half):
    y = deep - 26
    low, high = m.BASE_BOTTOM, deck_height(REAR_TOP) - 10
    wide = half - 9
    picture = rear_picture('base-rear', -wide, wide, low, high, y)
    part(whole, 'Base rear plate', box(-wide, wide, y - 2, y, low, high), 'panel black', pictures=[picture])
    part(
        whole,
        'Serial label',
        box(24, 96, y - 1, y + 0.5, 54, 82),
        'label',
        pictures=[rear_picture('base-label', 24, 96, 54, 82)],
    )
    for x, w in ((76, 32), (29, 32), (-31, 70)):
        part(whole, 'Base connector', box(x - w / 2, x + w / 2, y - 1, y + 6, 34, 44), 'steel', 1.5)
        part(whole, 'Base connector insert', box(x - w / 2 + 5, x + w / 2 - 5, y + 5, y + 6.6, 36, 42), 'black')
    part(whole, 'Fuse holder', cylinder('y', (-158, y, 90), 14, 9), 'black')
    part(whole, 'Base switch', cylinder('y', (-117, y, 88), 9, 7), 'steel')
    part(whole, 'Base switch lever', cylinder('y', (-117, y + 8, 88), 12, 2.6), 'chrome')
    part(whole, 'Power inlet', box(-160, -128, y - 1, y + 8, 32, 54), 'black', 2)
    for x in (-166, -122):
        part(whole, 'Power inlet screw', cylinder('y', (x, y, 43), 3, 3.4), 'chrome')
    for x in (-half + 22, half - 22, half - 40):
        for z in (36, high - 14):
            part(whole, 'Base rear screw', cylinder('y', (x, y, z), 2.5, 4), 'chrome')


def monitor(parent, at, tilt):
    y, z = pivot()
    hinge = m.MONITOR_BOTTOM
    whole = group('Monitor', parent, (at[0], at[1] + y, at[2] + hinge), tilt=-tilt)
    shift = (0, m.MONITOR_FRONT_Y - y, m.MONITOR_BOTTOM - hinge)
    inner = group('Monitor body', whole, shift)
    case = group('Monitor case', inner)
    shell(case)
    rear_grille(case)
    face(inner)
    display_inside.monitor_inside(inner)
    return whole


SEAM = m.MONITOR_BEZEL_DEPTH
SIDE = (
    (SEAM + 2, 0, 0, 1),
    (60, 0, 0, 1),
    (110, 3, 2, 0.95),
    (170, 14, 11, 0.85),
    (240, 32, 23, 0.65),
    (310, 51, 36, 0.45),
    (355, 64, 45, 0.3),
    (374, 70, 50, 0.2),
    (383, 76, 57, 0.1),
    (385, 82, 63, 0),
)


def section(y, rise, drop, bow):
    narrow = (m.MONITOR_WIDTH - m.MONITOR_REAR_WIDTH) * max(0, (y - 60) / 295) ** 1.15
    tuck = {374: 3, 383: 9, 385: 18}.get(y, 0)
    return (
        y,
        m.MONITOR_WIDTH - min(narrow, m.MONITOR_WIDTH - m.MONITOR_REAR_WIDTH) - tuck,
        rise,
        m.MONITOR_HEIGHT - drop,
        8 * bow,
        5 * bow,
    )


SECTIONS = [section(*s) for s in SIDE]


def front_section(y):
    return y, m.MONITOR_WIDTH, 0, m.MONITOR_HEIGHT, 8, 5


def outline(section, shrink=0, radius=None):
    y, width, low, high, bow_x, bow_z = section
    radius = radius or 11 + 15 * max(0, y - SEAM) / 330
    shape = bowed_rectangle(width - 2 * shrink, high - low - 2 * shrink, max(3, radius - shrink), bow_x, bow_z)
    return [(x, y, (low + high) / 2 + z) for x, z in shape]


def shell(whole):
    part(whole, 'Monitor shell', loft([outline(s) for s in SECTIONS]), 'cream', carve=[hollow(), recess()], smooth=40)
    part(
        whole,
        'Monitor seam',
        facing_out(loft([outline(front_section(y), 1.6) for y in (49, 55)], closed_ends=False)),
        'black',
        smooth=40,
    )
    front = [outline(front_section(y), shrink) for y, shrink in ((51, 0), (3, 0), (0.8, 0.8), (0, 3))]
    lip = [outline(front_section(y), shrink) for y, shrink in ((0, 9), (3, 11), (12, 11))]
    ring = loft(front + lip, closed_ends=False)
    part(whole.parent, 'Monitor front frame', ring, 'cream', smooth=40)


def hollow():
    sections = [outline(s, 5) for s in SECTIONS if s[0] < 380]
    return loft([[(x, SEAM - 9, z) for x, y, z in sections[0]], *sections])


def facing_out(ring):
    return Mesh(ring.vertices, [tuple(reversed(f)) for f in ring.faces])


def recess():
    slab = side_plate([(332, 329), (372, 320), (376, 311), (376, 244), (400, 244), (400, 360), (332, 360)], -112, 112)
    return slab


def rear_grille(whole):
    slats = grid_holes(26, 10, 8.4, 7.2, 6.6, 5.4, (0, 281), 2.6)
    mesh = front_plate(rectangle(-112, 112, 244, 318), 377, 379, slats)
    part(whole, 'Rear grille', mesh, 'black')
    part(whole, 'Rear grille dark', box(-111, 111, 376.2, 376.8, 244.5, 317), 'void')
    part(
        whole,
        'Rear grille hood',
        side_plate(
            [(332.5, 334.5), (355, 330), (374, 325), (381, 318), (381, 312), (376, 312), (372, 320), (332.5, 329.5)],
            -112,
            112,
        ),
        'black',
        0.6,
    )
    part(whole, 'Rear grille lock', cylinder('y', (8, 378, 284), 4, 5), 'steel')
    for x in (-108, 108):
        part(whole, 'Rear screw', cylinder('y', (x, 382, 182), 4.5, 6), 'chrome', 0.8)


def face(whole):
    glass_w, glass_h = 216, 284
    low = m.RASTER_BOTTOM + m.RASTER_HEIGHT / 2 - glass_h / 2
    middle = low + glass_h / 2
    front = outline(front_section(3), 11)
    second = outline(front_section(14), 16)
    hole = [(x, z) for x, z in bowed_rectangle(glass_w, glass_h, 9, 3, 3)]
    ring = loft(
        [front, second, [(x, 38, middle + z) for x, z in hole], [(x * 1.01, 52, middle + z * 1.01) for x, z in hole]],
        closed_ends=False,
    )
    part(whole, 'Screen bezel', ring, 'bezel', smooth=30)
    radius = 640

    def bulge(x, z):
        return radius - math.sqrt(radius**2 - x * x - z * z)

    def tube_point(u, v, w=glass_w + 14, h=glass_h + 14, lift=0):
        x, z = (u - 0.5) * w, (v - 0.5) * h
        return x, m.RASTER_DEEP - 6 + bulge(x, z) - lift, middle + z

    part(whole, 'Picture tube', patch_grid(tube_point, 20, 26), 'tube', smooth=60)
    w, h = m.RASTER_WIDTH, m.RASTER_HEIGHT
    raster = patch_grid(lambda u, v: tube_point(u, v, w, h, 1), 20, 26)
    part(
        whole,
        'Raster',
        raster,
        'phosphor',
        pictures=[front_picture('screen', -w / 2, w / 2, middle - h / 2, middle + h / 2, tolerance=0.5)],
        smooth=60,
    )
