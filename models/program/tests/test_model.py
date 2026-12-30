import json
import pathlib
import random
import unittest

import bmesh
import bpy
from mathutils import Vector

import build
import measures as m
import parts

CARD_LAYOUTS = json.loads((pathlib.Path(__file__).parents[1] / 'card-layouts.json').read_text())


def extent(name):
    bpy.context.view_layer.update()
    corners = []
    stack = [bpy.data.objects[name]]
    while stack:
        item = stack.pop()
        stack += item.children
        if item.type == 'MESH':
            corners += [item.matrix_world @ v.co * 1000 for v in item.data.vertices]
    return [(min(c[i] for c in corners), max(c[i] for c in corners)) for i in range(3)]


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
        self.assertSize('Diablo body', (17.5 * 25.4 + 22, None, None), 3)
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
