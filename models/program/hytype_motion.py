import math

import bpy

import hytype_measures as h
from flexible import reshape
from hytype_carriage import cable_loop, cable_name
from hytype_paper import sheet_mesh
from parts import MILLIMETRE


def restore():
    move_carriage_to(h.MIDDLE_COLUMN)
    turn_wheel_to(0)
    strike(0)
    feed_paper_to(0)


def move_carriage_to(column):
    x = (column - h.MIDDLE_COLUMN) * h.COLUMN_PITCH
    bpy.data.objects['Carriage'].location.x = x * MILLIMETRE
    for side in (-1, 1):
        reshape(bpy.data.objects[f'Carriage cable loop {cable_name(side)}'], cable_loop(side, x))


def turn_wheel_to(petal):
    bpy.data.objects['Print wheel'].rotation_euler.y = 2 * math.pi * petal / h.PETALS


def strike(reach):
    bpy.data.objects['Hammer'].location.y = reach * h.HAMMER_STROKE * MILLIMETRE


def feed_paper_to(fed):
    turned = fed / h.PLATEN_RADIUS
    bpy.data.objects['Platen'].rotation_euler.x = -turned
    bpy.data.objects['Paper feed drive gear'].rotation_euler.x = turned * h.PLATEN_GEAR_RADIUS / h.FEED_GEAR_RADIUS
    reshape(bpy.data.objects['Sheet'], sheet_mesh(fed))
