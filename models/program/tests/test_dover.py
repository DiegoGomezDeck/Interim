import unittest

import bpy
from mathutils import Vector

import dover
import dover_measures as d
import dover_motion as motion
import parts
from tests.crossings import crossings, extent
from tests.faces import bent_parts, inside_out_parts, reversed_parts

ASSEMBLIES = {
    'Body',
    'Casters',
    'Front doors',
    'Top covers',
    'Paper feeder',
    'Paper stack',
    'Receiving tray',
    'Delivered sheets',
    'Moving sheet',
}


def ray_meets(name, start, way, reach):
    item = bpy.data.objects[name]
    place = item.matrix_world.inverted()
    return item.ray_cast(place @ (Vector(start) / 1000), place.to_3x3() @ Vector(way), distance=reach / 1000)[0]


def places():
    bpy.context.view_layer.update()
    return {item.name: [round(value, 5) for row in item.matrix_world for value in row] for item in bpy.data.objects}


class DoverTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        parts.clear()
        dover.dover()
        cls.places_as_built = places()

    def setUp(self):
        motion.restore()

    def assertNothingCrosses(self, message=None):
        self.assertEqual(set(), crossings(ASSEMBLIES, ASSEMBLIES), message)

    def test_printer_has_the_size_measured_by_the_museum(self):
        ends = [extent(name, ASSEMBLIES) for name in ASSEMBLIES]
        for axis, inches in enumerate((68, 31.875, 41.5)):
            size = max(e[axis][1] for e in ends) - min(e[axis][0] for e in ends)
            self.assertAlmostEqual(inches * 25.4, size, delta=8)

    def test_the_printer_is_built_at_rest(self):
        self.assertEqual(places(), self.places_as_built)

    def test_wheels_stand_on_the_floor(self):
        self.assertAlmostEqual(0, extent('Casters', ASSEMBLIES)[2][0], delta=0.5)

    def test_nothing_goes_through_anything_else_while_a_sheet_comes_out(self):
        for way in (0, 0.2, 0.4, 0.6, 0.7, 0.8, 0.9, 1):
            motion.deliver(way)
            self.assertNothingCrosses(way)

    def test_a_sheet_starts_inside_the_printer_and_ends_in_the_tray(self):
        motion.deliver(0)
        self.assertGreater(extent('Moving sheet', ASSEMBLIES)[0][0], -d.HALF_WIDTH)
        motion.deliver(1)
        self.assertLess(extent('Moving sheet', ASSEMBLIES)[0][1], -d.HALF_WIDTH)

    def test_the_pile_of_delivered_sheets_grows(self):
        heights = []
        for sheets in (1, 100):
            motion.pile_up(sheets)
            heights.append(extent('Delivered sheets', ASSEMBLIES)[2][1])
        self.assertAlmostEqual(99 * d.SHEET_THICKNESS, heights[1] - heights[0], delta=3)
        self.assertNothingCrosses()

    def test_the_stack_shrinks_from_below_and_keeps_its_top_at_the_feeding_level(self):
        for sheets in (d.STACK_SHEETS, 500):
            motion.load_paper(sheets)
            low, high = extent('Paper stack', ASSEMBLIES)[2]
            self.assertAlmostEqual(d.FEED_LEVEL, high, delta=0.5)
            self.assertAlmostEqual(sheets * d.SHEET_THICKNESS + d.LIFT_THICKNESS, high - low, delta=1)
            self.assertNothingCrosses(sheets)

    def test_the_tray_takes_the_longest_paper_of_the_machine(self):
        front, rear = (extent(f'Tray panel {name}', ASSEMBLIES)[1] for name in ('front', 'rear'))
        self.assertGreater(rear[0] - front[1], 14 * 25.4)
        self.assertAlmostEqual(d.PAPER_MIDDLE, (front[1] + rear[0]) / 2, places=3)

    def test_the_bottom_of_the_tray_stands_three_eighths_of_an_inch_over_the_edge_of_its_panels(self):
        panel = extent('Tray panel front', ASSEMBLIES)[2]
        bottom = extent('Spring loaded bottom', ASSEMBLIES)[2]
        self.assertAlmostEqual(3 / 8 * 25.4, bottom[0] - panel[0], delta=1)

    def test_a_hand_reaches_the_pile_through_the_notch_of_the_tray(self):
        ways = [d.PAPER_MIDDLE, d.PAPER_MIDDLE + 120]
        stops = [ray_meets('Spring loaded bottom', (-d.TRAY_END - 50, y, d.TRAY_BOTTOM + 60), (1, 0, 0), 70) for y in ways]
        self.assertEqual([False, True], stops)

    def test_page_picture_covers_the_sheet_from_corner_to_corner(self):
        data = bpy.data.objects['Moving page'].data
        printed = [face for face in data.polygons if data.materials[face.material_index].name.startswith('picture:')]
        corners = {tuple(round(v) for v in data.uv_layers['UVMap'].data[i].uv) for f in printed for i in f.loop_indices}
        self.assertEqual({(0, 0), (0, 1), (1, 0), (1, 1)}, corners)

    def test_whoever_stands_at_the_tray_reads_the_page_the_right_way_up(self):
        data = bpy.data.objects['Moving page'].data
        printed = next(f for f in data.polygons if data.materials[f.material_index].name.startswith('picture:'))
        uv = {tuple(data.uv_layers['UVMap'].data[i].uv): data.vertices[data.loops[i].vertex_index].co for i in printed.loop_indices}
        self.assertGreater(uv[0, 1].x, uv[0, 0].x)
        self.assertLess(uv[1, 0].y, uv[0, 0].y)

    def test_every_surface_faces_the_viewer(self):
        self.assertEqual(set(), reversed_parts((0, 0.4, 0.5), 0.8, 4))
        self.assertEqual(set(), inside_out_parts())

    def test_a_rounded_edge_does_not_bend_the_light_of_the_flat_face_beside_it(self):
        self.assertEqual(set(), bent_parts())


if __name__ == '__main__':
    unittest.main()
