import math

import measures as m
from parts import group, lettering, part
from shapes import box, cylinder, loft, prism, rounded_rectangle

SLOPE = math.degrees(math.atan2(m.KEYBOARD_RIDGE_Z - m.KEYBOARD_FRONT_TOP, m.KEYBOARD_RIDGE_Y))
ROWS = (
    (
        ('ESC', -1, 1),
        ('1\n!', 0, 1),
        ('2\n@', 1, 1),
        ('3\n#', 2, 1),
        ('4\n$', 3, 1),
        ('5\n%', 4, 1),
        ('6\n~', 5, 1),
        ('7\n&', 6, 1),
        ('8\n*', 7, 1),
        ('9\n(', 8, 1),
        ('0\n)', 9, 1),
        ('-\n_', 10, 1),
        ('=\n+', 11, 1),
        ('\\\n|', 12, 1),
        ('LF', 13, 1),
        ('DEL', 14, 1),
    ),
    (
        ('TAB', -1, 2),
        *((c, 0.5 + i, 1) for i, c in enumerate('QWERTYUIOP')),
        ('[\n{', 10.5, 1),
        (']\n}', 11.5, 1),
        ('_\n^', 12.5, 1),
        ('BS', 13.5, 1),
        ('', 14.5, 1),
    ),
    (
        ('CTRL', -0.75, 2),
        *((c, 0.75 + i, 1) for i, c in enumerate('ASDFGHJKL')),
        (';\n:', 9.75, 1),
        ('\'\n"', 10.75, 1),
        ('RETURN', 12.25, 2),
        ('', 13.75, 1),
    ),
    (
        ('LOCK', -1.75, 1),
        ('SHIFT', -0.25, 2),
        *((c, 1.25 + i, 1) for i, c in enumerate('ZXCVBNM')),
        (',\n<', 8.25, 1),
        ('.\n>', 9.25, 1),
        ('/\n?', 10.25, 1),
        ('SHIFT', 11.75, 2),
        ('', 13.25, 1),
    ),
)
OPENING = [
    (-1.5, -0.5),
    (14.5, -0.5),
    (14.5, 0.5),
    (15, 0.5),
    (15, 1.5),
    (14.25, 1.5),
    (14.25, 2.5),
    (13.75, 2.5),
    (13.75, 3.5),
    (10.42, 3.5),
    (10.42, 4.5),
    (1.1, 4.5),
    (1.1, 3.5),
    (-2.25, 3.5),
    (-2.25, 2.5),
    (-1.75, 2.5),
    (-1.75, 1.5),
    (-2, 1.5),
    (-2, 0.5),
    (-1.5, 0.5),
]
DARK = {'ESC', 'LF', 'DEL', 'TAB', 'BS', '', 'CTRL', 'RETURN', 'LOCK', 'SHIFT'}


def on_top(mesh):
    return mesh.turned('x', SLOPE).moved(0, 0, m.KEYBOARD_FRONT_TOP)


def key_centre(column, row):
    return m.KEY_ONE_X + column * m.KEY_PITCH, m.KEY_ROW_ONE - row * m.KEY_PITCH


def keyboard(parent, at):
    whole = group('Keyboard', parent, at)
    shell(whole)
    for row, keys in enumerate(ROWS):
        for legend, column, width in keys:
            key(whole, legend, *key_centre(column, row), width)
    space_bar(whole)
    return whole


def shell(whole):
    front, back, deep = m.KEYBOARD_WIDTH / 2, m.KEYBOARD_BACK_WIDTH / 2, m.KEYBOARD_DEPTH
    low, high, ridge = m.KEYBOARD_FRONT_BOTTOM, m.KEYBOARD_FRONT_TOP, m.KEYBOARD_RIDGE_Z
    y = m.KEYBOARD_RIDGE_Y
    tail = back - 14
    sections = [
        [(-front, 0, low), (front, 0, low), (front, 0, high), (-front, 0, high)],
        [(-back, y, low), (back, y, low), (back, y, ridge), (-back, y, ridge)],
        [(-tail, deep, low), (tail, deep, low), (tail, deep, 34), (-tail, deep, 34)],
    ]
    outline = [(m.KEY_ONE_X + u * m.KEY_PITCH, m.KEY_ROW_ONE - v * m.KEY_PITCH) for u, v in OPENING]
    well = on_top(prism(outline, -9, 30))
    part(whole, 'Keyboard shell', loft(sections), 'keyboard shell', 4.5, carve=[well], segments=3)
    part(whole, 'Key well', on_top(prism(outline, -9.5, -8.5)), 'void')
    part(whole, 'Keyboard bottom', box(-front + 18, front - 18, 19, deep - 16, 1.5, low + 1), 'black', 2)
    for x in (-front + 30, front - 30):
        for foot_y in (34, deep - 30):
            part(whole, 'Keyboard foot', cylinder('z', (x, foot_y, 0), 3, 8), 'rubber')


def key_cap(width):
    pitch = m.KEY_PITCH
    base, crown = width * pitch - 1.1, width * pitch - 6.4
    sections = []
    for w, d, z, shift, r in (
        (base, pitch - 1.1, -4, 0, 1.2),
        (base, pitch - 1.1, -2.4, 0, 1.2),
        (crown + 0.8, 13.4, 7.4, 1, 2.4),
        (crown, 12.6, 8.3, 1, 2.4),
    ):
        sections.append([(x, y, z) for x, y in rounded_rectangle(w, d, r, 4, (0, shift))])
    rim = sections[-1]
    for scale, drop in ((0.75, 0.45), (0.4, 0.8)):
        sections.append([(x * scale, 1 + (y - 1) * scale, z - drop) for x, y, z in rim])
    return loft(sections)


def key(whole, legend, x, y, width):
    dark = legend in DARK
    name = 'Key ' + (legend.replace('\n', ' ') or 'blank')
    part(whole, name, on_top(key_cap(width).moved(x, y)), 'key dark' if dark else 'key light', smooth=50)
    if legend:
        key_legend(whole, name, legend, x, y, 'legend light' if dark else 'legend dark')


def key_legend(whole, name, legend, x, y, paint):
    lower, _, upper = legend.partition('\n')
    size = 6.6 if len(lower) == 1 and not upper else 5.2 if upper else 3.6 if len(lower) < 5 else 3
    places = ((upper, 3.7), (lower, -1.7)) if upper else ((lower, 1.5),)
    for text, offset in places:
        point = on_top(cylinder('z', (x, y + offset, 7.95), 0, 0, 3)).vertices[0]
        lettering(whole, name + ' legend', text, paint, size, point, (SLOPE, 0, 0), depth=0.02)


def space_bar(whole):
    x = m.KEY_ONE_X + 5.7 * m.KEY_PITCH
    y = key_centre(0, 4)[1]
    half = 4.52 * m.KEY_PITCH
    profile = [(-9, -4), (9, -4), (9, -2), (6.6, 6.5), (4.5, 7.6), (0, 7.2), (-4.5, 6.6), (-6.4, 5.4), (-9, -2)]
    bar = loft([[(x + side * (half - abs(side) * inset(z)), y + d, z) for d, z in profile] for side in (-1, 1)])
    part(whole, 'Space bar', on_top(bar), 'key light', 0.5)


def inset(z):
    return max(0, (z + 2) * 0.3)
