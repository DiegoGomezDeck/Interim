import unittest

import bpy
import numpy as np

import hytype
import hytype_measures as h
import hytype_motion as motion
import parts
from tests.crossings import corners_of, crossings, extent
from tests.faces import bent_parts, inside_out_parts, reversed_parts

ASSEMBLIES = {
    'Frame',
    'Electronics',
    'Platen',
    'Paper feed',
    'Paper bail',
    'Carriage',
    'Print wheel',
    'Hammer',
    'Ribbon cartridge',
    'Carriage cables',
    'Paper',
    'Cover',
}
JOINED = {
    ('Carriage cable loop left', 'Main board connector'),
    ('Carriage cable loop right', 'Main board connector'),
    ('Carriage cable loop left', 'Carriage connector'),
    ('Carriage cable loop right', 'Carriage connector'),
    ('Carriage cable clamp', 'Drive cable'),
    ('Hammer sleeve', 'Print hammer'),
}


class HyTypeTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        parts.clear()
        hytype.hytype()

    def setUp(self):
        motion.restore()

    def assertExtent(self, name, axis, inches, slack=3):
        low, high = extent(name, ASSEMBLIES)[axis]
        self.assertAlmostEqual(inches * 25.4, high - low, delta=slack, msg=name)

    def assertNothingCrosses(self, message=None, without=()):
        self.assertEqual(set(), crossings(ASSEMBLIES - set(without), ASSEMBLIES) - JOINED, message)

    def test_printer_has_the_size_of_its_manual(self):
        self.assertExtent('Platen', 0, 23.162)
        self.assertExtent('Frame', 1, 13.276, 8)

    def test_cover_has_the_size_of_its_manual(self):
        for axis, inches in enumerate((23.220, 15.578, 7.784)):
            self.assertExtent('Cover', axis, inches)

    def test_plates_hide_the_logic_boards_from_above(self):
        plates = [extent(name, ASSEMBLIES) for name in ('Front plate', 'Rear plate')]
        for name in ('Main logic board', 'Forward logic board'):
            board = extent(name, ASSEMBLIES)
            for plate in plates:
                self.assertGreater(plate[2][0], board[2][1], name)
        covered = sum(high - low for low, high in (plate[1] for plate in plates))
        self.assertGreater(covered, 0.6 * (extent('Main logic board', ASSEMBLIES)[1][1] - 7))

    def test_the_lid_closes_on_the_ledge_of_the_cover(self):
        lid, ledge = extent('Lid', ASSEMBLIES), extent('Cover ledge', ASSEMBLIES)
        self.assertLess(lid[2][0] - ledge[2][1], 1)

    def test_the_badge_of_diablo_lies_on_the_lid(self):
        lid, badge = extent('Lid', ASSEMBLIES), extent('Cover badge', ASSEMBLIES)
        self.assertLess(badge[1][0], lid[1][0] + 2)
        self.assertGreater(badge[2][0], lid[2][0])
        self.assertLess(badge[2][1], lid[2][1])

    def test_wheel_looks_the_same_after_each_of_its_96_steps(self):
        petals = bpy.data.objects['Petals']
        places = []
        for step in (0, 1):
            motion.turn_wheel_to(step)
            bpy.context.view_layer.update()
            places.append({tuple(np.round(corner, 1) + 0.0) for corner in corners_of(petals)})
        self.assertEqual(96, h.PETALS)
        self.assertGreater(len(places[0] & places[1]), 0.8 * len(places[0]))

    def test_nothing_goes_through_anything_else_along_the_line(self):
        for column in (0, 33, 66, 99, 131):
            motion.move_carriage_to(column)
            self.assertNothingCrosses(column)

    def test_nothing_goes_through_anything_else_while_the_paper_moves(self):
        for fed in (30, 150, 270):
            motion.feed_paper_to(fed)
            self.assertNothingCrosses(fed)

    def test_carriage_steps_a_tenth_of_an_inch_and_covers_the_13_2_inches_of_the_line(self):
        carriage = bpy.data.objects['Carriage']
        motion.move_carriage_to(0)
        first = carriage.location.x
        motion.move_carriage_to(1)
        self.assertAlmostEqual(0.00254, carriage.location.x - first)
        motion.move_carriage_to(132)
        self.assertAlmostEqual(0.0254 * 13.2, carriage.location.x - first)

    def test_wheel_turns_on_its_own_shaft(self):
        wheel = bpy.data.objects['Print wheel']
        before = wheel.matrix_world.col[1].copy()
        motion.turn_wheel_to(24)
        bpy.context.view_layer.update()
        self.assertLess((wheel.matrix_world.col[1] - before).length, 1e-6)
        self.assertAlmostEqual(np.pi / 2, wheel.rotation_euler.y)

    def test_a_petal_stands_in_front_of_the_hammer_at_each_step_of_the_wheel(self):
        for petal in (0, 1, 50):
            motion.turn_wheel_to(petal)
            bpy.context.view_layer.update()
            highest = max(corners_of(bpy.data.objects['Petals']), key=lambda corner: corner.z)
            self.assertLess(abs(highest.x), 1.5, petal)

    def test_hammer_reaches_the_petal_and_goes_back(self):
        hammer = bpy.data.objects['Hammer']
        rest = hammer.location.copy()
        motion.strike(1)
        self.assertAlmostEqual(h.HAMMER_STROKE / 1000, (hammer.location - rest).length, places=6)
        motion.strike(0)
        self.assertLess((hammer.location - rest).length, 1e-9)

    def test_platen_turns_with_the_paper_without_slipping(self):
        platen = bpy.data.objects['Platen']
        motion.feed_paper_to(0)
        start = platen.rotation_euler.x
        motion.feed_paper_to(25.4)
        self.assertAlmostEqual(25.4 / h.PLATEN_RADIUS, abs(platen.rotation_euler.x - start), places=5)

    def test_paper_keeps_its_length_and_touches_the_print_line(self):
        for fed in (60, 140, 250):
            motion.feed_paper_to(fed)
            path = [np.array(p) for p in hytype.sheet_line(fed)]
            length = sum(np.linalg.norm(b - a) for a, b in zip(path, path[1:]))
            self.assertAlmostEqual(h.PAPER_LENGTH, length, delta=0.5)
            nearest = min(np.linalg.norm(p - np.array(h.PRINT_POINT)) for p in path)
            self.assertLess(nearest, 2)

    def test_page_picture_covers_the_sheet_from_corner_to_corner(self):
        uv = np.array([c.uv for c in bpy.data.objects['Sheet'].data.uv_layers['UVMap'].data])
        self.assertEqual((0, 0), tuple(uv.min(0).round(3)))
        self.assertEqual((1, 1), tuple(uv.max(0).round(3)))

    def test_feet_stand_on_the_table(self):
        self.assertAlmostEqual(0, extent('Frame', ASSEMBLIES)[2][0], delta=0.5)

    def test_every_surface_faces_the_viewer(self):
        self.assertEqual(set(), reversed_parts((0, 0.17, 0.1), 0.3, 1.5))
        self.assertEqual(set(), inside_out_parts())

    def test_a_rounded_edge_does_not_bend_the_light_of_the_flat_face_beside_it(self):
        self.assertEqual(set(), bent_parts())


if __name__ == '__main__':
    unittest.main()
