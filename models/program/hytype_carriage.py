import math

import hytype_measures as h
from flexible import flexible
from parts import group, part
from shapes import (
    box,
    circle,
    cylinder,
    front_plate,
    merged,
    prism,
    rounded_rectangle,
    side_plate,
    tube,
)

CONNECTOR_X = 95
HUB_RADIUS = 19.5


def carriage(parent):
    whole = group('Carriage', parent)
    base(whole)
    head = group('Print head', whole, (0, *h.WHEEL_CENTRE), tilt=-h.HAMMER_TILT)
    motor(head)
    hammer_frame(head)
    platform(head)
    ribbon_motor(head)
    guides(head)
    print_wheel(head)
    hammer(head)
    ribbon_cartridge(head)
    return whole


def base(whole):
    part(whole, 'Carriage base', box(-33.5, 33.5, 24, 106, 88.5, 95), 'aluminium', 0.8)
    cheek = [(58, 95), (110, 95), (110, 118), (102, 140), (84, 148), (58, 138)]
    for left in (-33.5, 30):
        plate = side_plate(cheek, left, left + 3.5, [circle(3, 16, (92, h.CABLE_Z)), circle(7, 24, (74, 118))])
        part(whole, 'Carriage cheek', plate, 'aluminium', 0.5)
    part(whole, 'Carriage cable clamp', box(-8, 8, 86, 98, 95, 124), 'steel', 0.8)
    part(whole, 'Carriage connector', box(-16, 16, 19, 29, 108, 119), 'cream', 0.8)
    part(whole, 'Carriage connector post', box(-10, 10, 24, 29, 95, 108), 'aluminium', 0.5)
    for x in (-17, 17):
        y, z = h.FRONT_RAIL[0] - 8.1, h.FRONT_RAIL[1] - 8.1
        part(whole, 'Front roller', cylinder('x', (x - 3, y, z), 6, 5), 'steel', 0.5)
        part(whole, 'Front roller leg', box(x + 3.2, x + 5.7, y - 3, y + 1, z - 3, 89), 'steel', 0.4)
    for x in (-22, 22):
        top = h.REAR_RAIL[1] + h.RAIL_RADIUS + 5.1
        part(whole, 'Rear roller', cylinder('x', (x - 3, h.REAR_RAIL[0], top), 6, 5), 'steel', 0.5)
        part(whole, 'Rear roller arm', box(x + 3.2, x + 5.7, 104, 119, 88.7, 94), 'steel', 0.4)


def motor(head):
    part(head, 'Print wheel motor', cylinder('y', (0, -42, 0), 36, 22, 40), 'fan black', 0.8)
    part(head, 'Print wheel transducer', cylinder('y', (0, -56, 0), 14, 18, 40), 'aluminium', 0.8)
    part(head, 'Print wheel shaft', cylinder('y', (0, -6, 0), 2.5, 3), 'steel')


def hammer_frame(head):
    part(head, 'Hammer sleeve', cylinder('y', (0, -26, h.HAMMER_HEIGHT), 14, 4.6), 'steel', 0.5)
    part(head, 'Hammer frame', box(-6, 6, -24, -14, 22.3, 28.6), 'steel', 0.5)
    armature = [(-9, 21), (13, 21), (13, 30), (4, 40), (-4, 40), (-9, 30)]
    part(head, 'Hammer armature', front_plate(armature, -38, -36), 'steel', 0.3)
    for z in (22.5, 32):
        part(head, 'Hammer solenoid', cylinder('x', (12, -29, z + 4), 14, 4.2), 'copper', 0.5)
    part(head, 'Print intensity knob', cylinder('y', (-14, -36, 28), 8, 5), 'black', 0.8)


def platform(head):
    outline = [(-42, -95), (42, -95), (42, -30), (36, -22), (-36, -22), (-42, -30)]
    window = [(-26, -61), (26, -61), (26, -26), (-26, -26)]
    holes = [circle(4, 20, (x, y)) for x in (-34, 34) for y in (-38, -50, -62)]
    holes += [circle(5, 20, (x, -78)) for x in (-26, 0, 26)]
    part(head, 'Ribbon carriage platform', prism(outline, 14.5, 18.2, [window, *holes]), 'diablo blue', 0.4)
    for x in (-31, 31):
        part(head, 'Platform post', box(x - 2.5, x + 2.5, -72, -66, -6, 14.5), 'aluminium', 0.5)


def ribbon_motor(head):
    part(head, 'Ribbon drive motor', box(-57, -38, -76, -57, -10, 10), 'pedestal', 1)
    part(head, 'Ribbon drive mount', box(-41, -37, -72, -62, 10, 14.5), 'steel', 0.4)


def guides(head):
    part(head, 'Card guide', box(-36, 36, 0.9, 1.5, 9, 26), 'glass')
    for x in (-38, 35):
        part(head, 'Card guide bracket', box(x, x + 3, -20, 1.5, 6, 11), 'steel', 0.4)


def print_wheel(head):
    wheel = group('Print wheel', head)
    part(wheel, 'Petals', petals(), 'black', smooth=30)
    part(wheel, 'Wheel disc', cylinder('y', (0, -2.4, 0), 1.6, HUB_RADIUS, 64), 'black', 0.3)
    part(wheel, 'Wheel rim', cylinder('y', (0, -3.4, 0), 1, 12, 48), 'panel black', 0.3)
    part(wheel, 'Wheel hub', cylinder('y', (0, -0.8, 0), 6, 5, 32), 'panel black', 0.8)
    part(wheel, 'Wheel mark', front_plate(rounded_rectangle(2.4, 2.4, 0.2, 2, (0, 11.5)), -3.7, -3.4), 'button white')
    return wheel


def petals():
    stem = [(-0.45, HUB_RADIUS - 0.6), (0.45, HUB_RADIUS - 0.6), (0.6, h.WHEEL_RADIUS - 3), (-0.6, h.WHEEL_RADIUS - 3)]
    slug = [(-0.95, 30.9), (0.95, 30.9), (0.95, 33.5), (0, h.WHEEL_RADIUS), (-0.95, 33.5)]
    petal = front_plate(stem, -1.6, -0.9).joined(front_plate(slug, -1.6, 0))
    return merged([petal.turned('y', 360 * i / h.PETALS) for i in range(h.PETALS)])


def hammer(head):
    striker = group('Hammer', head)
    tip = -1.7 - h.HAMMER_STROKE
    part(striker, 'Print hammer', cylinder('y', (0, tip - 30, h.HAMMER_HEIGHT), 28, 2.6, 20), 'chrome', 0.4)
    part(striker, 'Hammer tip', box(-0.8, 0.8, tip - 3, tip, h.HAMMER_HEIGHT - 1.8, h.HAMMER_HEIGHT + 1.8), 'chrome')
    return striker


def ribbon_cartridge(head):
    whole = group('Ribbon cartridge', head)
    shell = [(-32, -118), (32, -118), (42, -106), (40, -9), (35, -9), (27, -64), (-27, -64), (-35, -9), (-40, -9)]
    shell.append((-42, -106))
    part(whole, 'Cartridge shell', prism(shell, 20, 37.5), 'panel black', 0.8)
    part(whole, 'Cartridge label', prism(rounded_rectangle(44, 16, 1, 3, (0, -90)), 37.5, 37.7), 'badge metal')
    part(whole, 'Ribbon advance knob', cylinder('z', (-30, -100, 37.5), 5, 7, 24), 'cream', 0.6)
    for sign in (-1, 1):
        ends = [(sign * 37.5, -9), (sign * 33, 0.3)]
        part(whole, 'Ribbon', ribbon_strip(ends), 'fan black')
    part(whole, 'Ribbon', ribbon_strip([(-33, 0.3), (33, 0.3)]), 'fan black')
    return whole


def ribbon_strip(ends):
    (x0, y0), (x1, y1) = sorted(ends)
    slope = 0.15 / math.hypot(x1 - x0, y1 - y0)
    across, along = -(y1 - y0) * slope, (x1 - x0) * slope
    outline = [(x0 - across, y0 - along), (x1 - across, y1 - along), (x1 + across, y1 + along), (x0 + across, y0 + along)]
    return prism(outline, 28.5, 36.5)


def carriage_cables(parent):
    whole = group('Carriage cables', parent)
    for side in (-1, 1):
        flexible(whole, f'Carriage cable loop {cable_name(side)}', cable_loop(side, 0), 'ribbon', 80)
    return whole


def cable_name(side):
    return 'left' if side < 0 else 'right'


def cable_loop(side, carriage_x):
    board, moving = side * CONNECTOR_X, carriage_x + side * 10
    outside = max(side * board, side * moving) * side
    bulge = side * min(205, side * outside + 45)
    path = [
        (board, 14, 44),
        (board, 14, 68),
        ((board + bulge) / 2, 14, 76),
        (bulge, 15, 84),
        ((moving + bulge) / 2, 19, 110),
        (moving, 22, 122),
        (moving, 23, 117),
    ]
    return tube(path, 2.5)
