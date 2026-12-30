import pathlib

import bpy
from mathutils import Vector

from palette import PAINTS
from parts import linear


def plain():
    for material in bpy.data.materials:
        tree, surface = material.node_tree, renewed_surface(material)
        colour = tree.nodes.new('ShaderNodeVertexColor')
        colour.layer_name = 'Color'
        tree.links.new(colour.outputs['Color'], surface.inputs['Base Color'])


def textured(folder):
    for item in [item for item in bpy.data.objects if item.get('only_plain')]:
        bpy.data.objects.remove(item)
    for material in bpy.data.materials:
        surface = renewed_surface(material)
        kind, name, *_ = material.name.split(':')
        texture = name if kind == 'picture' else paint_of(material).texture
        if texture:
            cover(material.node_tree, surface, pathlib.Path(folder) / f'{texture}.jpg')
    pack_textures()


def paint_of(material):
    return PAINTS[material.name.split(':')[-1]]


def renewed_surface(material):
    paint = paint_of(material)
    material.use_nodes = True
    material.diffuse_color = (*linear(paint.colour), 1)
    nodes, links = material.node_tree.nodes, material.node_tree.links
    nodes.clear()
    output, surface = nodes.new('ShaderNodeOutputMaterial'), nodes.new('ShaderNodeBsdfPrincipled')
    links.new(surface.outputs['BSDF'], output.inputs['Surface'])
    surface.inputs['Base Color'].default_value = material.diffuse_color
    surface.inputs['Roughness'].default_value = paint.roughness
    surface.inputs['Metallic'].default_value = paint.metallic
    surface.inputs['Alpha'].default_value = paint.alpha
    return surface


def cover(tree, surface, picture):
    texture = tree.nodes.new('ShaderNodeTexImage')
    texture.image = bpy.data.images.load(str(picture), check_existing=True)
    tree.links.new(texture.outputs['Color'], surface.inputs['Base Color'])


def pack_textures():
    bpy.ops.file.pack_all()
    for image in bpy.data.images:
        if image.packed_file:
            image.filepath = image.packed_files[0].filepath = '//' + pathlib.Path(image.filepath).name


def daylight():
    scene = bpy.context.scene
    world = scene.world or bpy.data.worlds.new('World')
    scene.world = world
    world.use_nodes = True
    world.node_tree.nodes['Background'].inputs[0].default_value = (0.93, 0.95, 1, 1)
    world.node_tree.nodes['Background'].inputs[1].default_value = 0.5
    for name, at, size, power in (
        ('Key', (-2.2, -2.6, 3), 1.8, 108),
        ('Fill', (2.8, -1.8, 1.8), 2.4, 40),
        ('Back', (0.5, 3.2, 2.6), 2, 63),
    ):
        light = bpy.data.lights.new(name, 'AREA')
        light.size, light.energy = size, power
        item = bpy.data.objects.new(name, light)
        item.location = at
        item.rotation_euler = (Vector((0, 0.3, 0.5)) - item.location).to_track_quat('-Z', 'Y').to_euler()
        scene.collection.objects.link(item)
