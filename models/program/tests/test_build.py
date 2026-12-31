import json
import pathlib
import struct
import tempfile
import unittest
import zipfile

import bpy
import cv2
import numpy as np

import build
import export
from palette import PAINTS


def contents(glb):
    data = glb.read_bytes()
    return json.loads(data[20 : 20 + struct.unpack('<I', data[12:16])[0]])


surface = export.surface_of


class BuildTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = pathlib.Path(tempfile.mkdtemp())
        cv2.imwrite(str(cls.folder / 'screenshot.png'), np.full((808, 606), 255, np.uint8))
        build.build(cls.folder / 'screenshot.png', cls.folder)
        for model in ('alto-ii', 'hytype', 'dover'):
            for name in ('textures', 'colors'):
                export.export(cls.folder / f'{model}-{name}.blend', cls.folder)

    def open(self, name, model='alto-ii'):
        bpy.ops.wm.open_mainfile(filepath=str(self.folder / f'{model}-{name}.blend'))

    def test_the_textures_travel_inside_the_blender_file_with_no_path_of_this_computer(self):
        self.open('textures')
        pictures = [image for image in bpy.data.images if image.type == 'IMAGE']
        self.assertTrue(pictures)
        for image in pictures:
            self.assertTrue(image.packed_file, image.name)
            for path in (image.filepath, image.packed_files[0].filepath):
                self.assertEqual('//' + pathlib.Path(path).name, path)

    def test_every_material_has_a_colour_and_none_is_left_without_its_texture(self):
        self.open('textures')
        for material in bpy.data.materials:
            colour = surface(material).inputs['Base Color']
            self.assertEqual(tuple(material.diffuse_color), tuple(colour.default_value), material.name)
            wanted = material.name.startswith('picture:') or PAINTS[material.name.split(':')[-1]].texture
            self.assertEqual(bool(wanted), colour.is_linked, material.name)

    def test_only_the_textured_version_has_pictures(self):
        self.assertTrue(contents(self.folder / 'alto-ii-textures.glb')['images'])
        self.assertNotIn('images', contents(self.folder / 'alto-ii-colors.glb'))

    def test_only_the_plain_version_has_its_colours_in_the_vertices(self):
        for name, coloured in (('textures', False), ('colors', True)):
            for mesh in contents(self.folder / f'alto-ii-{name}.glb')['meshes']:
                for primitive in mesh['primitives']:
                    self.assertEqual(coloured, 'COLOR_0' in primitive['attributes'], mesh['name'])

    def test_what_the_textures_show_is_modelled_only_in_the_plain_version(self):
        plain, textured = (
            {node['name'] for node in contents(self.folder / f'alto-ii-{name}.glb')['nodes']}
            for name in ('colors', 'textures')
        )
        self.assertEqual({'Diablo mark', 'Diablo name', 'Xerox name'}, plain - textured)
        self.assertEqual(set(), textured - plain)

    def test_there_is_a_usdz_of_each_version(self):
        for name, pictures in (('textures', True), ('colors', False)):
            names = zipfile.ZipFile(self.folder / f'alto-ii-{name}.usdz').namelist()
            self.assertEqual(pictures, any(file.endswith('.jpg') for file in names), name)

    def test_each_printer_has_a_picture_for_its_page_only_in_the_textured_version(self):
        for printer in ('hytype', 'dover'):
            self.open('textures', printer)
            self.assertTrue(bpy.data.images[f'{printer}-page.jpg'].packed_file)
            self.assertNotIn('images', contents(self.folder / f'{printer}-colors.glb'))

    def test_each_printer_keeps_the_parts_that_move(self):
        moving = {
            'hytype': {'Carriage', 'Print wheel', 'Hammer', 'Platen', 'Paper feed drive gear', 'Sheet', 'Cover', 'Cover lid'},
            'dover': {'Paper lift', 'Stacked paper', 'Delivered page', 'Moving sheet'},
        }
        for printer, parts in moving.items():
            for name in ('textures', 'colors'):
                names = {node['name'] for node in contents(self.folder / f'{printer}-{name}.glb')['nodes']}
                self.assertEqual(set(), parts - names, (printer, name))

    def test_glass_lets_light_through_in_usd(self):
        self.open('textures')
        glass = surface(bpy.data.materials['paint:glass'])
        export.let_light_through(glass)
        self.assertAlmostEqual(1 - PAINTS['glass'].alpha, glass.inputs['Transmission Weight'].default_value, places=5)


if __name__ == '__main__':
    unittest.main()
