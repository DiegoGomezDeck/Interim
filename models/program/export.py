import pathlib
import sys

import bpy


def export(blend, folder):
    bpy.ops.wm.open_mainfile(filepath=str(blend))
    for light in [item for item in bpy.data.objects if item.type == 'LIGHT']:
        bpy.data.objects.remove(light)
    textured = bool(bpy.data.images)
    target = pathlib.Path(folder) / pathlib.Path(blend).stem
    write_glb(target.with_suffix('.glb'), textured)
    write_usdz(target.with_suffix('.usdz'), textured)


def write_glb(target, textured):
    bpy.ops.export_scene.gltf(
        filepath=str(target),
        export_format='GLB',
        export_apply=True,
        export_texcoords=textured,
        export_vertex_color='NONE' if textured else 'MATERIAL',
    )


def write_usdz(target, textured):
    for material in bpy.data.materials:
        surface = surface_of(material)
        if not textured:
            flatten(material, surface)
        let_light_through(surface)
    bpy.ops.wm.usd_export(
        filepath=str(target),
        export_materials=True,
        generate_preview_surface=True,
        export_textures_mode='NEW',
        export_uvmaps=textured,
        convert_orientation=True,
    )


def surface_of(material):
    return next(node for node in material.node_tree.nodes if node.type == 'BSDF_PRINCIPLED')


def flatten(material, surface):
    colour = surface.inputs['Base Color']
    material.node_tree.links.remove(colour.links[0])
    colour.default_value = material.diffuse_color


def let_light_through(surface):
    surface.inputs['Transmission Weight'].default_value = 1 - surface.inputs['Alpha'].default_value


if __name__ == '__main__':
    for blend in sys.argv[2:]:
        export(blend, sys.argv[1])
