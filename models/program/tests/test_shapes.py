import collections
import math
import unittest

import shapes


def open_edges(mesh):
    edges = collections.Counter()
    for face in mesh.faces:
        for a, b in zip(face, face[1:] + face[:1]):
            edges[(a, b)] += 1
    return [e for e in edges if edges[e] != 1 or edges[e[::-1]] != 1]


class ShapesTest(unittest.TestCase):
    def test_box_is_closed_and_has_its_volume(self):
        box = shapes.box(0, 2, 0, 3, 0, 4)
        self.assertEqual([], open_edges(box))
        self.assertAlmostEqual(24, box.volume())

    def test_holes_are_taken_from_the_plate(self):
        plate = shapes.front_plate(
            shapes.rectangle(0, 10, 0, 10), 0, 2, [shapes.rectangle(2, 4, 2, 4), shapes.rectangle(6, 8, 6, 8)]
        )
        self.assertEqual([], open_edges(plate))
        self.assertAlmostEqual(2 * (100 - 8), plate.volume())

    def test_front_plate_keeps_its_front(self):
        low, high = shapes.front_plate(shapes.rectangle(0, 10, 0, 20), -5, 2).bounds()
        self.assertEqual([0, -5, 0], list(low))
        self.assertEqual([10, 2, 20], list(high))

    def test_side_plate_puts_the_outline_in_depth_and_height(self):
        plate = shapes.side_plate(shapes.rectangle(0, 10, 0, 20), 3, 4)
        self.assertEqual([4, 10, 20], list(plate.bounds()[1]))
        self.assertGreater(plate.volume(), 0)

    def test_concave_outline(self):
        outline = [(0, 0), (4, 0), (4, 4), (2, 4), (2, 2), (0, 2)]
        self.assertAlmostEqual(12, shapes.prism(outline, 0, 1).volume())

    def test_solids_face_outwards(self):
        for solid in (
            shapes.frustum([(2, 0), (1, 3)]),
            shapes.cylinder('x', (0, 0, 0), 5, 1),
            shapes.cylinder('y', (0, 0, 0), 5, 1),
            shapes.tube([(0, 0, 0), (5, 0, 0), (5, 5, 0)], 1),
            shapes.box(0, 1, 0, 1, 0, 1).mirrored(),
        ):
            self.assertEqual([], open_edges(solid))
            self.assertGreater(solid.volume(), 0)

    def test_cylinder_starts_where_told(self):
        low, high = shapes.cylinder('y', (1, 2, 3), 10, 1).bounds()
        self.assertAlmostEqual(2, low[1])
        self.assertAlmostEqual(12, high[1])

    def test_rounded_rectangle_keeps_its_size(self):
        xs, ys = zip(*shapes.rounded_rectangle(20, 10, 3))
        self.assertAlmostEqual(20, max(xs) - min(xs))
        self.assertAlmostEqual(10, max(ys) - min(ys))

    def test_bowed_rectangle_is_widest_in_the_middle(self):
        outline = shapes.bowed_rectangle(100, 200, 10, 5, 0)
        self.assertAlmostEqual(55, max(x for x, _ in outline), delta=0.1)
        self.assertAlmostEqual(100, max(y for _, y in outline), delta=0.1)

    def test_grid_holes_are_centred(self):
        holes = shapes.grid_holes(3, 2, 10, 20, 4, 2, centre=(5, 5))
        self.assertEqual(6, len(holes))
        self.assertAlmostEqual(5 - 10 - 2, min(x for hole in holes for x, _ in hole))

    def test_turning_a_quarter(self):
        x, y, z = shapes.Mesh([(1, 0, 0)], []).turned('z', 90).vertices[0]
        self.assertTrue(math.isclose(y, 1) and abs(x) < 1e-9 and z == 0)


if __name__ == '__main__':
    unittest.main()
