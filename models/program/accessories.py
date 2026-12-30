import measures as m
from parts import front_picture, group, part
from shapes import box, frustum, loft, prism, rounded_rectangle, side_plate, tube


def mouse(parent, at, turn=0):
    whole = group('Mouse', parent, at, turn=turn)
    wide, long, high = m.MOUSE
    sections = []
    for scale, z in (
        (0.985, 1.5),
        (1, 3),
        (0.985, 14),
        (0.95, high - 9),
        (0.915, high - 4),
        (0.87, high - 1.2),
        (0.78, high - 0.2),
    ):
        sections.append(
            [(x, y, z + (y / long) * 3 * (z > 14)) for x, y in barrel(wide * scale, long * (1 - (1 - scale) * 0.75))]
        )
    part(whole, 'Mouse shell', loft(sections), 'mouse', smooth=45)
    part(whole, 'Mouse plate', prism(barrel(wide * 0.9, long * 0.92), 0.8, 2), 'aluminium')
    for x in (-14.6, 0, 14.6):
        pill = [
            [
                (x + px, 17 + py, high + z + (17 + py) / long * 3 - 1)
                for px, py in rounded_rectangle(w, d, w / 2 - 0.1, 6)
            ]
            for w, d, z in ((13, 28, -1), (13, 28, 1.6), (11.4, 26.4, 2.8), (8, 23, 3.3))
        ]
        part(whole, 'Mouse button', loft(pill), 'mouse button', smooth=60)
    for x, y in ((0, -26), (-17, 24), (17, 24)):
        part(whole, 'Mouse ball', frustum([(1, 0), (3, 0.4), (4, 1.6)], 16).moved(x, y), 'chrome')
    return whole


def barrel(wide, long):
    outline = rounded_rectangle(wide, long, 6, 5)
    dense = []
    for a, b in zip(outline, outline[1:] + outline[:1]):
        dense += [(a[0] + (b[0] - a[0]) * i / 4, a[1] + (b[1] - a[1]) * i / 4) for i in range(4)]
    return [(x * taper(2 * y / long), y) for x, y in dense]


def taper(way):
    return 1 - (0.10 if way > 0 else 0.05) * way**2


def keyset(parent, at, turn=0):
    whole = group('Keyset', parent, at, turn=turn)
    wide, deep, high = m.KEYSET
    half = wide / 2
    part(
        whole,
        'Keyset tray',
        box(-half, half, 0, deep, 0, 13),
        'cream',
        1.5,
        carve=[box(-half + 7, half - 7, 7, deep - 45, 5, 30)],
    )
    part(whole, 'Keyset well', box(-half + 7, half - 7, 7, deep - 45, 4.6, 5.4), 'void')
    cheek = [(deep - 62, 6), (deep, 6), (deep, high - 1), (deep - 38, high - 1), (deep - 46, 24), (deep - 62, 13)]
    part(whole, 'Keyset cheek left', side_plate(cheek, -half, -half + 5), 'cream', 0.8)
    part(whole, 'Keyset cheek right', side_plate(cheek, half - 5, half), 'cream', 0.8)
    hood = [(deep - 45, 14), (deep - 1, 6), (deep - 1, high), (deep - 37, high), (deep - 45, 26)]
    label = front_picture('keyset-labels', -half + 6, half - 6, 14, 26, tolerance=0.8)
    part(whole, 'Keyset hood', side_plate(hood, -half + 5.6, half - 5.6), 'cream', 1.2, [label])
    for i in range(5):
        x = (i - 2) * 25.2
        paddle = box(x - 9.6, x + 9.6, 10, deep - 40, 13, 18).turned('x', 2, (0, deep - 40, 15))
        part(whole, 'Keyset paddle', paddle, 'keyset paddle', 1)
    return whole


def cable(parent, name, path_on_cabinet, radius=1.9):
    path = [(x, y, m.CABINET_HEIGHT + z) for x, y, z in path_on_cabinet]
    part(parent, name, tube(path, radius), 'rubber', smooth=80)
