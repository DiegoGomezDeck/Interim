import pathlib
import tempfile
import unittest

import cv2
import numpy as np

import textures as made
from palette import PAINTS

LAYOUT = {
    name: [[60, 100, 20, 'socket red', 'chip black'], [120, 60, 20, 'socket green', 'label']]
    for name in made.BOARD_TITLES
}


class MadeTexturesTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = pathlib.Path(tempfile.mkdtemp())
        screen = cls.folder / 'screenshot.png'
        cv2.imwrite(str(screen), np.full((808, 606), 255, np.uint8))
        cls.out = cls.folder / 'textures'
        made.make_all(cls.out, screen, LAYOUT)

    def picture(self, name):
        return cv2.imread(str(self.out / f'{name}.jpg')).astype(int)

    def test_tiles_have_no_seam(self):
        for name in {paint.texture for paint in PAINTS.values() if paint.texture}:
            tile = self.picture(name)
            for one, other, inside in ((tile[:, 0], tile[:, -1], tile[:, 1]), (tile[0], tile[-1], tile[1])):
                self.assertLess(abs(one - other).mean(), 3 + 2 * abs(one - inside).mean(), name)

    def test_painted_surfaces_keep_the_colour_of_their_paint(self):
        for paint in ('cabinet', 'cream', 'zinc', 'aluminium', 'bezel'):
            wanted = made.rgb(PAINTS[paint].colour)[::-1]
            self.assertLess(abs(self.picture(PAINTS[paint].texture).mean((0, 1)) - wanted).max(), 8, paint)

    def test_both_sides_of_the_cabinet_have_their_own_wear(self):
        left, right = self.picture('cabinet-side'), self.picture('cabinet-side-right')
        self.assertGreater(abs(left - right).mean(), 0.5)
        self.assertGreater(abs(left - right[:, ::-1]).mean(), 0.5)


if __name__ == '__main__':
    unittest.main()
