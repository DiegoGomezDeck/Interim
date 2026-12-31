import math

import bpy
import numpy as np
from mathutils import Matrix

from parts import MILLIMETRE, colour, to_blender, unwrap


def flexible(parent, name, mesh, paint, smooth=35):
    data = to_blender(name, mesh)
    item = bpy.data.objects.new(name, data)
    bpy.context.scene.collection.objects.link(item)
    colour(data, paint)
    unwrap(data, paint, ())
    data.transform(Matrix.Scale(MILLIMETRE, 4))
    data.shade_smooth()
    data.set_sharp_from_angle(angle=math.radians(smooth))
    item.parent = parent
    return item


def reshape(item, mesh):
    item.data.vertices.foreach_set('co', np.array(mesh.vertices, float).ravel() * MILLIMETRE)
    item.data.update()
