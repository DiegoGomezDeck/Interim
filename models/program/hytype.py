import math

import hytype_measures as h
from hytype_carriage import CONNECTOR_X, carriage, carriage_cables
from hytype_cover import cover
from hytype_paper import paper, sheet_line
from parts import group, part
from shapes import box, circle, cylinder, front_plate, frustum, merged, prism, side_plate

__all__ = ['hytype', 'sheet_line']

COMPONENT_PAINTS = ('ribbon', 'power blue', 'olive', 'chip black', 'socket red', 'zinc', 'chip black')
INSIDE = h.HALF_FRAME - h.FRAME_THICKNESS / 2 - 0.5


def hytype():
    whole = group('Diablo HyType I')
    frame(whole)
    electronics(whole)
    platen(whole)
    paper_feed(whole)
    paper_bail(whole)
    carriage(whole)
    carriage_cables(whole)
    paper(whole)
    cover(whole)
    return whole


def frame(parent):
    whole = group('Frame', parent)
    for name, centre in (('left', -h.HALF_FRAME), ('right', h.HALF_FRAME)):
        half = h.FRAME_THICKNESS / 2
        part(whole, f'Side frame {name}', side_plate(h.FRAME_OUTLINE, centre - half, centre + half), 'panel black', 0.4)
        for y in h.FOOT_Y:
            foot = [(13.8, 0), (15.2, 9.5), (17, 9.6), (17, 11), (13, 11.2), (12, 13), (4, 16), (4, 19)]
            part(whole, 'Foot', frustum(foot, 40).moved(centre, y), 'rubber')
    part(whole, 'Front panel', box(-INSIDE, INSIDE, 2, 4, 33, 66), 'diablo blue', 0.4)
    plates(whole)
    for name, (y, z) in (('Front rail', h.FRONT_RAIL), ('Rear rail', h.REAR_RAIL)):
        part(whole, name, cylinder('x', (-INSIDE, y, z), 2 * INSIDE, h.RAIL_RADIUS, 32), 'chrome')
    part(whole, 'Cross channel', box(-INSIDE, INSIDE, 55, 75, 66, 78), 'aluminium', 0.5)
    part(whole, 'Rear shaft', cylinder('x', (-INSIDE, 291.4, 151), 2 * INSIDE, 5), 'steel')
    for sign in (-1, 1):
        cable_end(whole, sign)
    for y in (h.PULLEYS_Y[0] - h.PULLEY_RADIUS, h.PULLEYS_Y[1] + h.PULLEY_RADIUS):
        part(whole, 'Drive cable', cylinder('x', (-h.PULLEY_X, y, h.CABLE_Z), 2 * h.PULLEY_X, 0.7, 10), 'steel')
    motor = cylinder('x', (-196, 270, 95), 74, 36, 48)
    part(whole, 'Carriage drive motor', motor, 'pedestal', 1.5)
    part(whole, 'Carriage drive pulley', cylinder('x', (-214, 270, 95), 16, 15, 32), 'aluminium', 0.8)
    return whole


def plates(whole):
    ways = [box(x - 18, x + 18, 5, 23, 60, 70) for x in (-CONNECTOR_X, CONNECTOR_X)]
    part(whole, 'Front plate', box(-INSIDE, INSIDE, 4.5, 44, 63.5, 65), 'ear metal', carve=ways)
    part(whole, 'Rear plate', box(-206, 206, 76, 232, 62, 63.5), 'ear metal')


def cable_end(whole, sign):
    for y in h.PULLEYS_Y:
        holes = [circle(3.2, 16, (11 * math.cos(a), 11 * math.sin(a))) for a in [math.pi * i / 3 for i in range(6)]]
        pulley = prism(circle(h.PULLEY_RADIUS - 0.4, 40), -2.4, 2.4, holes)
        part(whole, 'Cable pulley', pulley.moved(sign * h.PULLEY_X, y, h.CABLE_Z), 'aluminium', 0.4)
        part(whole, 'Pulley pin', cylinder('z', (sign * h.PULLEY_X, y, 110), 13, 3), 'steel', 0.3)
    bracket = box(221.5, 256, 94, 166, 106, 110)
    part(whole, 'Pulley bracket', bracket if sign > 0 else bracket.mirrored(), 'aluminium', 0.6)
    stop = [
        (-221, 143),
        (-216, 135),
        (-214, 127),
        (-207, 108),
        (-213, 91),
        (-222, 92),
        (-229, 108),
        (-239, 109),
        (-252, 76),
        (-244, 68),
        (-218, 66),
        (-210, 63),
        (-211, 56),
        (-240, 58),
        (-262, 64),
        (-265, 56),
        (-268, 57),
        (-267, 93),
        (-256, 117),
        (-233, 128),
        (-227, 141),
    ]
    casting = front_plate(stop, 78, 85)
    part(whole, 'Mechanical stop', casting if sign < 0 else casting.mirrored(), 'aluminium', 0.6)


def electronics(parent):
    whole = group('Electronics', parent)
    part(whole, 'Main logic board', box(-214, 214, 60, 305, 30, 31.6), 'board green')
    part(whole, 'Forward logic board', box(-214, 214, 7, 56, 30, 31.6), 'board green')
    part(whole, 'Logic chips', rows_of_chips(), 'chip black')
    for x in (-CONNECTOR_X, CONNECTOR_X):
        part(whole, 'Main board connector', box(x - 14, x + 14, 9, 19, 31.6, 47), 'cream', 0.6)
    part(whole, 'Heat sink', heat_sink(), 'panel black')
    part(whole, 'Combo board', box(-208, 208, 317, 319, 44, 172), 'board clear')
    for i, paint in enumerate(COMPONENT_PAINTS):
        part(whole, 'Combo components', merged(combo_components()[i :: len(COMPONENT_PAINTS)]), paint)
    return whole


def rows_of_chips():
    return merged(
        [
            box(x - 9.5, x + 9.5, y - 3.2, y + 3.2, 32, 35.5)
            for x in range(-196, 197, 28)
            for y in (*range(72, 300, 14), 26, 40)
            if abs(abs(x) - CONNECTOR_X) > 26 or y > 60
        ]
    )


def combo_components():
    return [
        box(x - 1.4, x + 1.4, 313, 316.6, z - 5, z + 5)
        for row, z in enumerate((64, 84, 104, 124, 144, 162))
        for x in range(-198 + row % 3, 199, 9)
    ]


def heat_sink():
    outline = [(-INSIDE, 321), (INSIDE, 321), (INSIDE, 330)]
    for x in range(210, -211, -12):
        outline += [(x + 2, 330), (x + 1.2, 336.8), (x - 1.2, 336.8), (x - 2, 330)]
    return prism([*outline, (-INSIDE, 330)], 36, 181)


def platen(parent):
    whole = group('Platen', parent, (0, *h.PLATEN_AXIS))
    half = h.PLATEN_LENGTH / 2
    part(whole, 'Platen roller', cylinder('x', (-half, 0, 0), 2 * half, h.PLATEN_RADIUS, 96), 'rubber', 0.6)
    part(whole, 'Platen shaft', cylinder('x', (-276, 0, 0), 552, 6.8, 32), 'steel')
    for sign in (-1, 1):
        knob = [(8.5, 256), (8.5, 266), (12, 282), (30, 283), (32, 284), (h.KNOB_RADIUS, 290), (31, h.KNOB_REACH)]
        part(whole, 'Platen knob', turned_part(knob, sign), 'black', smooth=40)
        collar = [(16.8, 248.6), (16.8, 254.6)]
        part(whole, 'Platen collar', turned_part(collar, sign), 'aluminium', 0.6)
    part(whole, 'Platen gear', gear(h.PLATEN_GEAR_RADIUS, 72), 'steel')
    return whole


def turned_part(profile, sign):
    shape = frustum(profile, 72).mapped(lambda p: (p[2], p[0], p[1]))
    return shape if sign > 0 else shape.mirrored()


def gear(radius, teeth, holes=()):
    outline = []
    for i in range(teeth):
        for part_of_tooth, reach in ((0, radius - 1.1), (0.3, radius - 1.1), (0.45, radius), (0.8, radius)):
            angle = 2 * math.pi * (i + part_of_tooth) / teeth
            outline.append((reach * math.cos(angle), reach * math.sin(angle)))
    return side_plate(outline, *h.GEAR_X, holes)


def paper_feed(parent):
    whole = group('Paper feed', parent)
    wheel = group('Paper feed drive gear', whole, (0, *h.FEED_GEAR_AXIS))
    holes = [circle(5.5, 20, (18 * math.cos(a), 18 * math.sin(a))) for a in [2 * math.pi * i / 5 for i in range(5)]]
    part(wheel, 'Intermediate gear', gear(h.FEED_GEAR_RADIUS, 90, holes), 'black')
    part(wheel, 'Intermediate gear pin', cylinder('x', (221.5, 0, 0), 12.5, 4), 'steel', 0.3)
    y, z = h.MOTOR_GEAR_AXIS
    part(whole, 'Motor gear', gear(h.MOTOR_GEAR_RADIUS, 11).moved(0, y, z), 'steel')
    part(whole, 'Paper feed motor', cylinder('x', (178, y, z), 38, 27, 40), 'fan black', 1)
    middle_y, middle_z = h.PLATEN_AXIS
    for degrees in (240, 300):
        a = math.radians(degrees)
        y, z = middle_y + 24.3 * math.cos(a), middle_z + 24.3 * math.sin(a)
        part(whole, 'Pressure roller shaft', cylinder('x', (-196, y, z), 392, 1.8), 'steel')
        for x in (-150, -50, 50, 150):
            part(whole, 'Pressure roller', cylinder('x', (x - 17, y, z), 34, 5, 24), 'rubber', 0.5)
    part(whole, 'Paper cradle', cradle(), 'steel', smooth=60)
    lever = [(217, 176), (228, 176), (229, 186), (240, 206), (233, 210), (221, 189)]
    part(whole, 'Pressure release lever', side_plate(lever, 238, 241.5), 'steel', 0.5)
    part(whole, 'Pressure release shaft', cylinder('x', (222, 222.5, 181), 21, 3), 'steel', 0.3)
    return whole


def cradle():
    (y, z), steps = h.PLATEN_AXIS, 24
    arc = [math.radians(232 + (342 - 232) * i / steps) for i in range(steps + 1)]
    outer = [(y + 31.2 * math.cos(a), z + 31.2 * math.sin(a)) for a in arc]
    inner = [(y + 30.2 * math.cos(a), z + 30.2 * math.sin(a)) for a in arc]
    return side_plate([*outer, *reversed(inner)], -190, 190)


def paper_bail(parent):
    whole = group('Paper bail', parent)
    y, z = h.BAIL_ROD
    part(whole, 'Bail rod', cylinder('x', (-207, y, z), 414, 3.2, 20), 'chrome')
    for x in h.BAIL_ROLLERS_X:
        for start, wide, paint in ((-7, 5, 'rubber'), (-1.8, 3.6, 'button white'), (2, 5, 'rubber')):
            part(whole, 'Bail roller', cylinder('x', (x + start, y, z), wide, 5, 28), paint, 0.4)
    arm = [(130, 146), (138, 146), (138, 172), (149, 194), (147, 219), (138, 219), (137, 196), (130, 176)]
    for left in (-210, 206):
        part(whole, 'Bail arm', side_plate(arm, left, left + 4), 'aluminium', 0.5)
    return whole
