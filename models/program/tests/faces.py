import math
import random

import bmesh
import bpy
import numpy as np
from mathutils import Vector


def meshes():
    return [item for item in bpy.data.objects if item.type == 'MESH']


def reversed_parts(centre, spread, distance):
    chance, found = random.Random(1), set()
    graph = bpy.context.evaluated_depsgraph_get()
    for _ in range(40000):
        sight = Vector([chance.gauss(0, 1) for _ in range(3)]).normalized()
        aim = Vector(centre) + Vector([chance.uniform(-spread, spread) for _ in range(3)])
        hit, _, normal, _, item, _ = bpy.context.scene.ray_cast(graph, aim - sight * distance, sight)
        if hit and normal.dot(sight) > 0.01:
            found.add(item.name)
    return found


def inside_out_parts():
    return {item.name for item in meshes() if is_inside_out(item.data)}


def is_inside_out(data):
    work = bmesh.new()
    work.from_mesh(data)
    closed = all(edge.is_manifold for edge in work.edges)
    volume = work.calc_volume(signed=True)
    work.free()
    return closed and volume <= 0


def bent_parts():
    return {item.name for item in meshes() if has_a_bent_face(item.data)}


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
