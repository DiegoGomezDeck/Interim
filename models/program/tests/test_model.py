import itertools
import json
import math
import pathlib
import random
import re
import unittest

import bmesh
import bpy
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree

import build
import measures as m
import parts

ASSEMBLIES = {
    'Cabinet',
    'Front panel',
    'Platform',
    'Chassis',
    'Diablo 31',
    'Monitor base',
    'Monitor',
    'Keyboard',
    'Keyboard cable',
    'Mouse',
    'Mouse cable',
    'Keyset',
    'Keyset cable',
}
CARD_LAYOUTS = json.loads((pathlib.Path(__file__).parents[1] / 'card-layouts.json').read_text())


def solids(name):
    item = bpy.data.objects[name]
    below = [solid for child in item.children if child.name not in ASSEMBLIES for solid in solids(child.name)]
    return [item, *below] if item.type == 'MESH' else below


def corners_of(item):
    return [item.matrix_world @ vertex.co * 1000 for vertex in item.data.vertices]


def crossings(assemblies, moved=None):
    bpy.context.view_layer.update()
    moved = moved or {}
    placed = [(name, Solid(item, moved.get(name, (0, 0, 0)))) for name in sorted(assemblies) for item in solids(name)]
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


def extent(name):
    bpy.context.view_layer.update()
    corners = [corner for item in solids(name) for corner in corners_of(item)]
    return [(min(c[i] for c in corners), max(c[i] for c in corners)) for i in range(3)]


def has_a_bent_face(data):
    largest_beside = np.zeros((len(data.vertices), 2))
    for face in data.polygons:
        for vertex in face.vertices:
            largest_beside[vertex] = sorted((*largest_beside[vertex], face.area))[1:]
    return any(
        face.area > 20 * largest_beside[data.loops[corner].vertex_index][0]
        and face.normal.angle(data.corner_normals[corner].vector, 0) > math.radians(5)
        for face in data.polygons
        for corner in face.loop_indices
        if face.area == largest_beside[data.loops[corner].vertex_index][1]
    )


class ModelTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        parts.clear()
        build.alto_ii(CARD_LAYOUTS)

    def assertSize(self, name, published, slack):
        for (low, high), wanted in zip(extent(name), published):
            if wanted:
                self.assertAlmostEqual(wanted, high - low, delta=slack, msg=name)

    def test_cabinet_has_the_size_measured_by_the_museum(self):
        self.assertSize('Cabinet top', (508, 724, None), 14)
        self.assertAlmostEqual(546, m.CABINET_HEIGHT, delta=4)

    def test_keyboard_has_the_size_measured_by_the_museum(self):
        self.assertSize('Keyboard', (425, 177, None), 4)

    def test_monitor_base_has_the_size_measured_by_the_museum(self):
        self.assertSize('Monitor base', (470, 432, None), 6)

    def test_mouse_has_the_size_measured_by_the_museum(self):
        self.assertSize('Mouse', (51, 76, 41), 4)

    def test_keyset_has_the_size_measured_by_the_museum(self):
        self.assertSize('Keyset', (140, 146, 38), 4)

    def test_drive_has_the_size_of_its_manual(self):
        self.assertSize('Diablo body', (17.5 * 25.4 + 6, None, None), 3)
        self.assertAlmostEqual(6.875 * 25.4, extent('Diablo body')[2][1] - extent('Diablo body')[2][0], delta=6)

    def test_chassis_and_drive_fit_inside_the_cabinet(self):
        half = m.CABINET_WIDTH / 2 - 8
        for name in ('Chassis', 'Diablo body'):
            (x0, x1), (_, y1), (z0, z1) = extent(name)
            self.assertGreater(x0, -half, name)
            self.assertLess(x1, half, name)
            self.assertLess(y1, m.CABINET_DEPTH, name)
            self.assertLess(z1, m.CABINET_HEIGHT - 12, name)
        self.assertLess(extent('Chassis')[2][1], extent('Diablo body')[2][0])

    def test_keyset_and_mouse_stand_on_the_cabinet_in_front_of_the_keyboard(self):
        keyboard_front = extent('Keyboard')[1][0]
        for name in ('Keyset', 'Mouse'):
            (x0, x1), (y0, y1), (z0, _) = extent(name)
            self.assertGreater(x0, -m.CABINET_WIDTH / 2, name)
            self.assertLess(x1, m.CABINET_WIDTH / 2, name)
            self.assertGreater(y0, 0, name)
            self.assertLess(y1, keyboard_front, name)
            self.assertAlmostEqual(m.CABINET_HEIGHT, z0, delta=0.5, msg=name)
        self.assertLess(extent('Keyset')[0][1], extent('Mouse')[0][0])

    def test_nothing_goes_through_anything_else_closed_or_while_it_opens(self):
        joined = {
            ('Monitor cable', 'Monitor shell'),
            ('Monitor shell', 'Pedestal'),
            ('Keyboard cable', 'Keyboard shell'),
            ('Keyset cable', 'Keyset hood'),
            ('Keyset cable', 'Keyset tray'),
            ('Mouse cable', 'Mouse shell'),
        }
        self.assertEqual(set(), crossings(ASSEMBLIES) - joined)
        for way in (0.25, 0.5, 0.75, 1):
            opened = {'Chassis': (0, -330 * way, 0), 'Diablo 31': (0, -250 * way, 0)}
            self.assertEqual(set(), crossings(ASSEMBLIES - {'Front panel'}, opened) - joined, way)

    def test_what_moves_or_shows_inside_has_room(self):
        spindle = {('Platter', 'Spindle'), ('Platter hub', 'Spindle')}
        self.assertEqual(set(), crossings({'Cartridge', 'Diablo body'}) - spindle)
        self.assertEqual(set(), crossings({'Cathode ray tube', 'Monitor electronics'}))
        self.assertEqual(set(), crossings({'Base inside', 'Base shell'}))
        self.assertEqual(set(), crossings({'Head positioner', 'Diablo boards'}))
        self.assertEqual(set(), crossings({'Head positioner', 'Diablo rear'}))

    def test_wheels_stand_on_the_floor(self):
        self.assertAlmostEqual(m.FLOOR, extent('Platform')[2][0], delta=0.5)

    def test_every_surface_seen_from_outside_faces_the_viewer(self):
        chance, reversed_parts = random.Random(1), set()
        graph = bpy.context.evaluated_depsgraph_get()
        centre = Vector((0, 0.35, 0.45))
        for _ in range(40000):
            sight = Vector([chance.gauss(0, 1) for _ in range(3)]).normalized()
            aim = centre + Vector([chance.uniform(-0.5, 0.5) for _ in range(3)])
            hit, _, normal, _, item, _ = bpy.context.scene.ray_cast(graph, aim - sight * 3, sight)
            if hit and normal.dot(sight) > 0.01:
                reversed_parts.add(item.name)
        self.assertEqual(set(), reversed_parts)

    def test_every_closed_part_faces_outwards(self):
        for item in bpy.data.objects:
            if item.type == 'MESH':
                work = bmesh.new()
                work.from_mesh(item.data)
                if all(edge.is_manifold for edge in work.edges):
                    self.assertGreater(work.calc_volume(signed=True), 0, item.name)
                work.free()

    def test_a_rounded_edge_does_not_bend_the_light_of_the_flat_face_beside_it(self):
        bent = {item.name for item in bpy.data.objects if item.type == 'MESH' and has_a_bent_face(item.data)}
        self.assertEqual(set(), bent)

    def test_every_face_has_colour_and_place_in_the_texture(self):
        for item in bpy.data.objects:
            if item.type == 'MESH':
                self.assertIn('Color', item.data.color_attributes, item.name)
                self.assertTrue(item.data.uv_layers, item.name)

    def test_no_part_carries_a_material_it_does_not_use(self):
        for item in bpy.data.objects:
            if item.type == 'MESH' and item.data.polygons:
                self.assertEqual(
                    set(range(len(item.data.materials))), {f.material_index for f in item.data.polygons}, item.name
                )


if __name__ == '__main__':
    unittest.main()
