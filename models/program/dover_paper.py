import math

import dover_measures as d
from parts import group, material, part
from shapes import box

SLOPE = math.radians(d.TRAY_SLOPE)
TRAY_FOOT = d.TRAY_BOTTOM + d.TRAY_CLEARANCE + 3
TRAY_HEAD = (-d.HALF_WIDTH - 3, TRAY_FOOT + (d.SHEET_WIDTH + d.TRAY_ROOM) * math.sin(SLOPE))
INSIDE = (-d.HALF_WIDTH + d.SHEET_WIDTH / 2 + 5, d.EXIT_HEIGHT)
HALF_LENGTH = d.SHEET_LENGTH / 2


def down_the_tray(along, above):
    c, s = math.cos(SLOPE), math.sin(SLOPE)
    return TRAY_HEAD[0] - along * c - above * s, TRAY_HEAD[1] - along * s + above * c


def paper_stack(parent):
    whole = group('Paper stack', parent, (d.HALF_WIDTH + 130, d.PAPER_MIDDLE, d.FEED_LEVEL))
    half = d.SHEET_WIDTH / 2
    height = d.STACK_SHEETS * d.SHEET_THICKNESS
    part(whole, 'Stacked paper', box(-half, half, -HALF_LENGTH, HALF_LENGTH, -height, 0), 'paper')
    lift = group('Paper lift', whole, (0, 0, -height))
    plate = box(-half + 4, half - 4, -HALF_LENGTH - 2, HALF_LENGTH + 2, -d.LIFT_THICKNESS, 0)
    part(lift, 'Lift plate', plate, 'steel', 0.5)
    return whole


def delivered_sheets(parent):
    whole = group('Delivered sheets', parent)
    sloped(whole, down_the_tray(d.SHEET_WIDTH / 2, 0))
    pile = part(whole, 'Delivered page', page_box(1), 'paper')
    print_on_top(pile)
    pile.scale.z = d.SHEET_THICKNESS
    return whole


def moving_sheet(parent):
    whole = group('Moving sheet', parent, (INSIDE[0], d.PAPER_MIDDLE, INSIDE[1]))
    print_on_top(part(whole, 'Moving page', page_box(0.3), 'paper'))
    return whole


def sloped(whole, place):
    whole.location = (place[0] / 1000, d.PAPER_MIDDLE / 1000, place[1] / 1000)
    whole.rotation_euler = (0, -SLOPE, 0)


def page_box(height):
    half = d.SHEET_WIDTH / 2
    return box(-half, half, -HALF_LENGTH, HALF_LENGTH, 0, height)


def print_on_top(item):
    data = item.data
    data.materials.append(material('picture:dover-page:paper'))
    top = max(data.polygons, key=lambda face: face.center.z)
    top.material_index = 1
    for loop in top.loop_indices:
        x, y, _ = data.vertices[data.loops[loop].vertex_index].co
        data.uv_layers['UVMap'].data[loop].uv = (float(y < 0), float(x > 0))
