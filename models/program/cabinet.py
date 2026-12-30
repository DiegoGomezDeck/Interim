import measures as m
from parts import front_picture, group, left_picture, part, right_picture
from shapes import (
    box,
    circle,
    cylinder,
    front_plate,
    frustum,
    grid_holes,
    prism,
    rectangle,
    rounded_rectangle,
    side_plate,
)

HALF = m.CABINET_WIDTH / 2
DEEP = m.CABINET_DEPTH
HIGH = m.CABINET_HEIGHT
WALL = 8


def cabinet(parent):
    whole = group('Cabinet', parent)
    side(whole, -1)
    side(whole, 1)
    part(whole, 'Cabinet top', box(-HALF, HALF, 0, DEEP, HIGH - 12, HIGH), 'cabinet', 2.5)
    part(whole, 'Cabinet top lip', box(-HALF + WALL, HALF - WALL, 2, 14, HIGH - 22, HIGH - 11), 'cabinet')
    part(whole, 'Cabinet floor', box(-HALF + 3, HALF - 3, 6, DEEP - 6, 0, 14), 'cabinet', 1)
    for sign in (-1, 1):
        rack_rail(whole, 'front', sign, 24)
        rack_rail(whole, 'rear', sign, DEEP - 6)
    panel(group('Front panel', whole))
    return whole


def side(whole, sign):
    name = 'left' if sign < 0 else 'right'
    wall = box(-HALF, -HALF + WALL, 0, DEEP, 0, HIGH - 12.4)
    pocket = side_plate(
        rounded_rectangle(m.HANDLE_WIDTH, m.HANDLE_HEIGHT, 5, centre=(m.HANDLE_Y, m.HANDLE_Z)), -HALF - 5, -HALF + 17
    )
    rim = side_plate(
        rounded_rectangle(m.HANDLE_WIDTH, m.HANDLE_HEIGHT, 5, centre=(m.HANDLE_Y, m.HANDLE_Z)),
        -HALF - 1.6,
        -HALF + 1,
        [rounded_rectangle(m.HANDLE_WIDTH - 9, m.HANDLE_HEIGHT - 9, 3, centre=(m.HANDLE_Y, m.HANDLE_Z))],
    )
    grip = box(
        -HALF + 1,
        -HALF + 6,
        m.HANDLE_Y - m.HANDLE_WIDTH / 2,
        m.HANDLE_Y + m.HANDLE_WIDTH / 2,
        m.HANDLE_Z + 8,
        m.HANDLE_Z + m.HANDLE_HEIGHT / 2,
    )
    groove = side_plate(
        rectangle(16, DEEP - 16, 14, HIGH - 24),
        -HALF - 5,
        -HALF + 0.8,
        [rectangle(17.6, DEEP - 17.6, 15.6, HIGH - 25.6)],
    )
    back = box(
        -HALF + 5,
        -HALF + 18.5,
        m.HANDLE_Y - m.HANDLE_WIDTH / 2 - 2,
        m.HANDLE_Y + m.HANDLE_WIDTH / 2 + 2,
        m.HANDLE_Z - m.HANDLE_HEIGHT / 2 - 2,
        m.HANDLE_Z + m.HANDLE_HEIGHT / 2 + 2,
    )
    pieces = (
        [wall, pocket, rim, grip, groove] if sign < 0 else [p.mirrored() for p in (wall, pocket, rim, grip, groove)]
    )
    picture = (
        left_picture('cabinet-side', 0, DEEP, 0, HIGH)
        if sign < 0
        else right_picture('cabinet-side-right', 0, DEEP, 0, HIGH)
    )
    part(whole, f'Cabinet {name} side', pieces[0], 'cabinet', 2.5, [picture], carve=[pieces[1], pieces[4]])
    part(whole, f'Handle rim {name}', pieces[2], 'cabinet', 0.6)
    part(whole, f'Handle back {name}', back if sign < 0 else back.mirrored(), 'cabinet', carve=[pieces[1]])
    part(whole, f'Handle grip {name}', pieces[3], 'cabinet', 1)


def rack_rail(whole, name, sign, y):
    x = sorted((sign * (HALF - WALL), sign * (HALF - WALL - 20)))
    holes = [circle(3.2, 10, ((x[0] + x[1]) / 2, z)) for z in range(24, int(HIGH) - 24, 16)]
    part(
        whole,
        f'Rack rail {name} {"left" if sign < 0 else "right"}',
        front_plate(rectangle(x[0], x[1], 14, HIGH - 22), y, y + 3, holes),
        'cabinet',
    )


def panel(whole):
    left, right = -m.PANEL_WIDTH / 2, m.PANEL_WIDTH / 2
    front, bottom, top = m.PANEL_FRONT, m.PANEL_BOTTOM, m.PANEL_TOP
    slots = grid_holes(
        6,
        13,
        m.SLOT_PITCH_X,
        m.SLOT_PITCH_Z,
        m.SLOT_WIDTH,
        m.SLOT_HEIGHT,
        (m.SLOT_CENTRE_X, m.SLOT_BOTTOM_Z + 6 * m.SLOT_PITCH_Z),
    )
    latches = [rounded_rectangle(22, 45, 1.5, 2, (x, m.LATCH_Z)) for x in (-m.LATCH_X, m.LATCH_X)]
    picture = front_picture('front-panel', left, right, bottom, top, front)
    part(
        whole,
        'Front panel face',
        front_plate(rectangle(left, right, bottom, top), front, front + 2.5, slots + latches),
        'cabinet',
        pictures=[picture],
    )
    rim = front_plate(
        rounded_rectangle(right - left, top - bottom, 2, centre=(0, (top + bottom) / 2)),
        front + 0.05,
        front + 34,
        [rounded_rectangle(right - left - 5, top - bottom - 5, 2, centre=(0, (top + bottom) / 2))],
    )
    part(whole, 'Front panel edge', rim, 'cabinet')
    for x in (-m.LATCH_X, m.LATCH_X):
        plate = front_plate(rounded_rectangle(21.4, 44.4, 1.5, 2, (x, m.LATCH_Z)), front + 1.2, front + 6)
        part(
            whole,
            'Panel latch',
            plate,
            'steel',
            pictures=[front_picture('panel-latch', x - 11, x + 11, m.LATCH_Z - 22.5, m.LATCH_Z + 22.5)],
        )
        part(
            whole,
            'Panel latch lip',
            box(x - 9, x + 9, front - 0.4, front + 2, m.LATCH_Z - 20, m.LATCH_Z - 15),
            'steel',
            0.5,
        )


def platform(parent):
    whole = group('Platform', parent)
    part(whole, 'Platform tray', box(-270, 270, 4, DEEP - 4, -5, -2), 'platform', 0.8)
    for sign in (-1, 1):
        fold = front_plate([(-271, -5), (-268, -5), (-268, 44), (-271, 44)], 4, DEEP - 4)
        wing = prism(wing_outline(), 42, 45)
        pieces = [fold, wing] if sign < 0 else [fold.mirrored(), wing.mirrored()]
        name = 'left' if sign < 0 else 'right'
        part(whole, f'Platform fold {name}', pieces[0], 'platform', 0.8)
        part(whole, f'Platform wing {name}', pieces[1], 'platform', 0.8)
        for y in (45, DEEP - 45):
            caster(whole, sign * 322, y)
    return whole


def wing_outline():
    corner = rounded_rectangle(80, DEEP - 8, 26, 6, (-311, DEEP / 2))
    return [(x if x < -300 else -271, y if x < -300 else (4 if y < DEEP / 2 else DEEP - 4)) for x, y in corner]


def caster(whole, x, y):
    ball = m.CASTER_DIAMETER / 2
    centre = m.FLOOR + ball
    profile = [
        (max(0.5, (ball**2 - h**2) ** 0.5), h)
        for h in (-ball, -0.92 * ball, -0.75 * ball, -0.5 * ball, -0.25 * ball, 0, 0.3 * ball)
    ]
    part(
        whole,
        'Caster ball',
        frustum(profile, 28).moved(0, 0, centre).turned('y', 22, (0, 0, centre)).moved(x, y),
        'steel',
    )
    hood = [
        (max(4, (ball**2 - h**2) ** 0.5 + 1.6), h)
        for h in (0.3 * ball, 0.5 * ball, 0.7 * ball, 0.86 * ball, 0.96 * ball)
    ]
    part(
        whole,
        'Caster hood',
        frustum(hood, 28).moved(0, 0, centre).turned('y', 22, (0, 0, centre)).moved(x, y),
        'chrome',
    )
    part(whole, 'Caster stem', cylinder('z', (x, y, centre + 0.7 * ball), 42 - centre - 0.7 * ball, 6), 'steel')
