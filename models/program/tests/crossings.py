import itertools
import re

import bpy
import numpy as np
from mathutils.bvhtree import BVHTree


def solids(name, assemblies):
    item = bpy.data.objects[name]
    below = [
        solid for child in item.children if child.name not in assemblies for solid in solids(child.name, assemblies)
    ]
    return [item, *below] if item.type == 'MESH' else below


def corners_of(item):
    return [item.matrix_world @ vertex.co * 1000 for vertex in item.data.vertices]


def extent(name, assemblies):
    bpy.context.view_layer.update()
    corners = [corner for item in solids(name, assemblies) for corner in corners_of(item)]
    return [(min(c[i] for c in corners), max(c[i] for c in corners)) for i in range(3)]


def crossings(chosen, assemblies, moved=None):
    bpy.context.view_layer.update()
    moved = moved or {}
    placed = [
        (name, Solid(item, moved.get(name, (0, 0, 0)))) for name in sorted(chosen) for item in solids(name, assemblies)
    ]
    return {
        tuple(sorted((one.name, other.name)))
        for (assembly, one), (another, other) in itertools.combinations(placed, 2)
        if assembly != another and one.crosses(other)
    }


class Solid:
    TOUCH = 0.5

    def __init__(self, item, moved):
        corners = np.array(corners_of(item)) + moved
        self.name = re.sub(r'\.\d+$', '', item.name)
        self.low, self.high = corners.min(0), corners.max(0)
        self.surface = BVHTree.FromPolygons(corners.tolist(), [tuple(face.vertices) for face in item.data.polygons])

    def crosses(self, other):
        shared = np.minimum(self.high, other.high) - np.maximum(self.low, other.low)
        return shared.min() > self.TOUCH and bool(self.surface.overlap(other.surface))
