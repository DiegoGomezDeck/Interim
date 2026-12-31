import math

import bpy

import dover_measures as d
from dover_paper import TRAY_SLOPE, down_the_tray

INSIDE = (-d.HALF_WIDTH + d.SHEET_WIDTH / 2 + 5, d.EXIT_HEIGHT)
OUTSIDE = (-d.HALF_WIDTH - d.SHEET_WIDTH / 2 - 6, d.EXIT_HEIGHT)
FREE = 0.6


def restore():
    load_paper(d.STACK_SHEETS)
    pile_up(1)
    deliver(0)


def load_paper(sheets):
    bpy.data.objects['Stacked paper'].scale.z = sheets / d.STACK_SHEETS
    bpy.data.objects['Paper lift'].location.z = -sheets * d.SHEET_THICKNESS / 1000


def pile_up(sheets):
    bpy.data.objects['Delivered page'].scale.z = sheets * d.SHEET_THICKNESS


def deliver(way):
    sheet = bpy.data.objects['Moving sheet']
    if way <= FREE:
        place, fallen = between(INSIDE, OUTSIDE, way / FREE), 0
    else:
        fallen = (way - FREE) / (1 - FREE)
        place = between(OUTSIDE, resting_place(), fallen**2)
    sheet.location = (place[0] / 1000, d.PAPER_MIDDLE / 1000, place[1] / 1000)
    sheet.rotation_euler = (0, -math.radians(TRAY_SLOPE) * fallen, 0)


def resting_place():
    pile = bpy.data.objects['Delivered page'].scale.z
    return down_the_tray(d.SHEET_WIDTH / 2, pile + 0.2)


def between(start, end, way):
    return tuple(a + (b - a) * way for a, b in zip(start, end))
