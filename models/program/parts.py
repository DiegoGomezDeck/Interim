import math
from dataclasses import dataclass

import bmesh
import bpy
import numpy as np
from mathutils import Matrix, Vector

from palette import PAINTS

MILLIMETRE = 0.001


@dataclass(frozen=True)
class Picture:
    name: str
    origin: tuple
    across: tuple
    up: tuple
    tolerance: float = 0.9

    def normal(self):
        n = np.cross(self.across, self.up)
        return n / np.linalg.norm(n)

    def coordinates(self, point):
        offset = np.subtract(point, self.origin)
        return tuple(
            float(np.dot(offset, side) / np.dot(side, side))
            for side in (np.array(self.across, float), np.array(self.up, float))
        )

    def covers(self, centre, normal):
        u, v = self.coordinates(centre)
        return np.dot(normal, self.normal()) > self.tolerance and -0.001 <= u <= 1.001 and -0.001 <= v <= 1.001


def front_picture(name, x0, x1, z0, z1, y=0, tolerance=0.9):
    return Picture(name, (x0, y, z0), (x1 - x0, 0, 0), (0, 0, z1 - z0), tolerance)


def rear_picture(name, x0, x1, z0, z1, y=0, tolerance=0.9):
    return Picture(name, (x1, y, z0), (x0 - x1, 0, 0), (0, 0, z1 - z0), tolerance)


def left_picture(name, y0, y1, z0, z1, x=0, tolerance=0.9):
    return Picture(name, (x, y1, z0), (0, y0 - y1, 0), (0, 0, z1 - z0), tolerance)


def right_picture(name, y0, y1, z0, z1, x=0, tolerance=0.9):
    return Picture(name, (x, y0, z0), (0, y1 - y0, 0), (0, 0, z1 - z0), tolerance)


def clear():
    bpy.ops.wm.read_factory_settings(use_empty=True)


def group(name, parent=None, at=(0, 0, 0), tilt=0, turn=0):
    empty = bpy.data.objects.new(name, None)
    empty.empty_display_size = 0.05
    bpy.context.scene.collection.objects.link(empty)
    empty.parent = parent
    empty.location = Vector(at) * MILLIMETRE
    empty.rotation_euler = (math.radians(tilt), 0, math.radians(turn))
    return empty


def part(parent, name, mesh, paint, bevel=0, pictures=(), carve=(), smooth=35, segments=2):
    data = to_blender(name, mesh)
    item = bpy.data.objects.new(name, data)
    bpy.context.scene.collection.objects.link(item)
    if bevel:
        round_edges(item, bevel, segments)
    for cutter in carve:
        subtract(item, cutter)
    colour(item.data, paint)
    unwrap(item.data, paint, pictures)
    item.data.transform(Matrix.Scale(MILLIMETRE, 4))
    shade(item, smooth)
    item.parent = parent
    return item


def shade(item, smooth):
    item.data.shade_smooth()
    item.data.set_sharp_from_angle(angle=math.radians(smooth))
    item.modifiers.new('large faces stay flat', 'WEIGHTED_NORMAL').keep_sharp = True
    apply_modifiers(item)


def to_blender(name, mesh):
    data = bpy.data.meshes.new(name)
    data.from_pydata(mesh.vertices, [], mesh.faces)
    data.update()
    return data


def round_edges(item, width, segments):
    work = bmesh.new()
    work.from_mesh(item.data)
    bmesh.ops.remove_doubles(work, verts=work.verts, dist=1e-4)
    bmesh.ops.dissolve_limit(work, angle_limit=math.radians(1), verts=work.verts, edges=work.edges)
    sharp = [e for e in work.edges if len(e.link_faces) == 2 and e.calc_face_angle(0) > math.radians(30)]
    bmesh.ops.bevel(work, geom=sharp, offset=width, segments=segments, profile=0.5, affect='EDGES', clamp_overlap=True)
    work.to_mesh(item.data)
    work.free()


def subtract(item, cutter):
    tool = bpy.data.objects.new('cutter', to_blender('cutter', cutter))
    bpy.context.scene.collection.objects.link(tool)
    change = item.modifiers.new('carve', 'BOOLEAN')
    change.operation, change.solver, change.object = 'DIFFERENCE', 'EXACT', tool
    apply_modifiers(item)
    bpy.data.objects.remove(tool)


def apply_modifiers(item):
    bpy.context.view_layer.update()
    changed = bpy.data.meshes.new_from_object(item.evaluated_get(bpy.context.evaluated_depsgraph_get()))
    item.modifiers.clear()
    item.data = changed


def colour(data, paint):
    layer = data.color_attributes.new('Color', 'BYTE_COLOR', 'CORNER')
    rgba = [*linear(PAINTS[paint].colour), 1]
    layer.data.foreach_set('color', rgba * len(data.loops))


def linear(code):
    channels = [int(code[i : i + 2], 16) / 255 for i in (1, 3, 5)]
    return [c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4 for c in channels]


def unwrap(data, paint, pictures):
    data.materials.clear()
    data.materials.append(material('paint:' + paint))
    for picture in pictures:
        data.materials.append(material('picture:' + picture.name + ':' + paint))
    uv = data.uv_layers.new(name='UVMap')
    tile = PAINTS[paint].tile
    for face in data.polygons:
        chosen = next((i for i, picture in enumerate(pictures) if picture.covers(face.center, face.normal)), None)
        face.material_index = 0 if chosen is None else chosen + 1
        for loop in face.loop_indices:
            point = data.vertices[data.loops[loop].vertex_index].co
            uv.data[loop].uv = (
                box_uv(point, face.normal, tile) if chosen is None else pictures[chosen].coordinates(point)
            )
    drop_unused_materials(data)


def drop_unused_materials(data):
    used = {face.material_index for face in data.polygons}
    for index in reversed(range(len(data.materials))):
        if index not in used:
            data.materials.pop(index=index)


def box_uv(point, normal, tile):
    axis = max(range(3), key=lambda i: abs(normal[i]))
    u, v = ((point[1], point[2]), (point[0], point[2]), (point[0], point[1]))[axis]
    return u / tile, v / tile


def material(name):
    return bpy.data.materials.get(name) or bpy.data.materials.new(name)


def lettering(parent, name, text, paint, size, at, turn=(0, 0, 0), align='CENTER', depth=0.05):
    curve = bpy.data.curves.new(name, 'FONT')
    curve.body, curve.size, curve.align_x, curve.align_y = text, size, align, 'CENTER'
    curve.resolution_u, curve.extrude = 2, depth
    shape = bpy.data.objects.new(name, curve)
    bpy.context.scene.collection.objects.link(shape)
    bpy.context.view_layer.update()
    data = bpy.data.meshes.new_from_object(shape.evaluated_get(bpy.context.evaluated_depsgraph_get()))
    bpy.data.objects.remove(shape)
    place = (
        Matrix.Translation(at)
        @ Matrix.Rotation(math.radians(turn[2]), 4, 'Z')
        @ Matrix.Rotation(math.radians(turn[1]), 4, 'Y')
        @ Matrix.Rotation(math.radians(turn[0]), 4, 'X')
    )
    data.transform(place)
    data.materials.clear()
    item = bpy.data.objects.new(name, data)
    bpy.context.scene.collection.objects.link(item)
    while data.uv_layers:
        data.uv_layers.remove(data.uv_layers[0])
    colour(data, paint)
    unwrap(data, paint, ())
    data.transform(Matrix.Scale(MILLIMETRE, 4))
    data.shade_flat()
    item.parent = parent
    return item


def only_plain(item):
    item['only_plain'] = True
    return item
