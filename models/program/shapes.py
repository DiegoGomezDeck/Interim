import math
from dataclasses import dataclass, field

import numpy as np
from mathutils import Vector
from mathutils.geometry import tessellate_polygon


@dataclass
class Mesh:
    vertices: list = field(default_factory=list)
    faces: list = field(default_factory=list)

    def joined(self, *others):
        vertices, faces = list(self.vertices), list(self.faces)
        for other in others:
            base = len(vertices)
            vertices += other.vertices
            faces += [tuple(base + i for i in face) for face in other.faces]
        return Mesh(vertices, faces)

    def moved(self, x=0, y=0, z=0):
        return self.mapped(lambda p: (p[0] + x, p[1] + y, p[2] + z))

    def turned(self, axis, degrees, about=(0, 0, 0)):
        turn = rotation(axis, degrees)
        about = np.array(about, float)
        return self.mapped(lambda p: tuple(turn @ (np.array(p) - about) + about))

    def mirrored(self):
        return Mesh([(-x, y, z) for x, y, z in self.vertices], [tuple(reversed(f)) for f in self.faces])

    def mapped(self, change):
        return Mesh([tuple(map(float, change(v))) for v in self.vertices], self.faces)

    def bounds(self):
        points = np.array(self.vertices)
        return points.min(0), points.max(0)

    def volume(self):
        total = 0
        for face in self.faces:
            a, *rest = [np.array(self.vertices[i]) for i in face]
            for b, c in zip(rest, rest[1:]):
                total += np.dot(a, np.cross(b, c)) / 6
        return total


def rotation(axis, degrees):
    c, s = math.cos(math.radians(degrees)), math.sin(math.radians(degrees))
    return np.array(
        {
            'x': [[1, 0, 0], [0, c, -s], [0, s, c]],
            'y': [[c, 0, s], [0, 1, 0], [-s, 0, c]],
            'z': [[c, -s, 0], [s, c, 0], [0, 0, 1]],
        }[axis]
    )


def merged(meshes):
    return Mesh().joined(*meshes)


def rounded_rectangle(width, height, radius, steps=5, centre=(0, 0)):
    radius = max(min(radius, width / 2 - 1e-3, height / 2 - 1e-3), 1e-3)
    points = []
    for corner, (sx, sy) in enumerate(((1, -1), (1, 1), (-1, 1), (-1, -1))):
        cx, cy = sx * (width / 2 - radius), sy * (height / 2 - radius)
        for i in range(steps + 1):
            angle = math.radians(-90 + corner * 90 + 90 * i / steps)
            points.append((centre[0] + cx + radius * math.cos(angle), centre[1] + cy + radius * math.sin(angle)))
    return points


def bowed_rectangle(width, height, radius, bow_x, bow_y, steps=6, side=8):
    corners = rounded_rectangle(width, height, radius, steps)
    n, points = steps + 1, []
    for corner in range(4):
        arc = corners[corner * n : (corner + 1) * n]
        after = corners[(corner + 1) * n % len(corners)]
        points += arc
        points += [tuple(np.array(arc[-1]) + (np.array(after) - arc[-1]) * i / side) for i in range(1, side)]
    return [
        (
            x + math.copysign(bow_x * (1 - (2 * y / height) ** 2), x) * min(1, abs(2 * x / width)) ** 8,
            y + math.copysign(bow_y * (1 - (2 * x / width) ** 2), y) * min(1, abs(2 * y / height)) ** 8,
        )
        for x, y in points
    ]


def circle(radius, steps=32, centre=(0, 0)):
    return [
        (centre[0] + radius * math.cos(2 * math.pi * i / steps), centre[1] + radius * math.sin(2 * math.pi * i / steps))
        for i in range(steps)
    ]


def rectangle(x0, x1, y0, y1):
    return [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]


def signed_area(outline):
    return sum(a[0] * b[1] - b[0] * a[1] for a, b in zip(outline, outline[1:] + outline[:1])) / 2


def counterclockwise(outline):
    return outline if signed_area(outline) > 0 else outline[::-1]


def prism(outline, bottom, top, holes=()):
    outline = counterclockwise(list(outline))
    holes = [counterclockwise(list(hole))[::-1] for hole in holes]
    loops = [outline, *holes]
    flat = [p for loop in loops for p in loop]
    count = len(flat)
    vertices = [(x, y, bottom) for x, y in flat] + [(x, y, top) for x, y in flat]
    if holes or not is_convex(outline):
        triangles = tessellate_polygon([[Vector((x, y, 0)) for x, y in loop] for loop in loops])
        triangles = [t if signed_area([flat[i] for i in t]) > 0 else t[::-1] for t in triangles]
        triangles = [t for t in triangles if abs(signed_area([flat[i] for i in t])) > 1e-9]
    else:
        triangles = [tuple(range(count))]
    faces = [tuple(reversed(t)) for t in triangles] + [tuple(i + count for i in t) for t in triangles]
    start = 0
    for loop in loops:
        n = len(loop)
        for i in range(n):
            a, b = start + i, start + (i + 1) % n
            faces.append((a, b, b + count, a + count))
        start += n
    return Mesh(vertices, faces)


def is_convex(outline):
    turns = []
    for a, b, c in zip(outline, outline[1:] + outline[:1], outline[2:] + outline[:2]):
        turns.append((b[0] - a[0]) * (c[1] - b[1]) - (b[1] - a[1]) * (c[0] - b[0]))
    return min(turns) >= -1e-9


def front_plate(outline, front, back, holes=()):
    return prism(outline, -back, -front, holes).mapped(lambda p: (p[0], -p[2], p[1]))


def side_plate(outline, left, right, holes=()):
    return prism(outline, left, right, holes).mapped(lambda p: (p[2], p[0], p[1]))


def box(x0, x1, y0, y1, z0, z1):
    return prism(rectangle(x0, x1, y0, y1), z0, z1)


def loft(sections, closed_ends=True):
    n = len(sections[0])
    vertices = [tuple(map(float, p)) for section in sections for p in section]
    faces = []
    for k in range(len(sections) - 1):
        for i in range(n):
            j = (i + 1) % n
            faces.append((k * n + i, k * n + j, (k + 1) * n + j, (k + 1) * n + i))
    if closed_ends:
        faces.append(tuple(reversed(range(n))))
        faces.append(tuple(range((len(sections) - 1) * n, len(sections) * n)))
    mesh = Mesh(vertices, faces)
    return mesh if not closed_ends or mesh.volume() > 0 else Mesh(vertices, [tuple(reversed(f)) for f in faces])


def frustum(profile, steps=32):
    return loft([[(x, y, z) for x, y in circle(radius, steps)] for radius, z in profile])


def cylinder(axis, start, length, radius, steps=24):
    disc = frustum([(radius, 0), (radius, length)], steps)
    turn = {'z': lambda p: p, 'y': lambda p: (p[0], p[2], -p[1]), 'x': lambda p: (p[2], p[0], p[1])}[axis]
    return disc.mapped(turn).moved(*start)


def tube(path, radius, steps=8, smooth=6):
    points = spline([np.array(p, float) for p in path], smooth)
    sections, normal = [], None
    for i, point in enumerate(points):
        tangent = points[min(i + 1, len(points) - 1)] - points[max(i - 1, 0)]
        tangent = tangent / np.linalg.norm(tangent)
        if normal is None:
            normal = np.cross(tangent, [0, 0, 1] if abs(tangent[2]) < 0.9 else [1, 0, 0])
        normal = normal - tangent * np.dot(normal, tangent)
        normal = normal / np.linalg.norm(normal)
        side = np.cross(tangent, normal)
        sections.append(
            [
                point + radius * (math.cos(a) * normal + math.sin(a) * side)
                for a in (2 * math.pi * k / steps for k in range(steps))
            ]
        )
    return loft(sections)


def spline(points, smooth):
    if len(points) < 3 or smooth < 2:
        return points
    padded = [2 * points[0] - points[1], *points, 2 * points[-1] - points[-2]]
    result = []
    for a, b, c, d in zip(padded, padded[1:], padded[2:], padded[3:]):
        for i in range(smooth):
            t = i / smooth
            result.append(
                0.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t**3)
            )
    return result + [points[-1]]


def patch_grid(function, columns, rows):
    vertices = [function(i / columns, j / rows) for j in range(rows + 1) for i in range(columns + 1)]
    n = columns + 1
    return Mesh(
        vertices,
        [(j * n + i, j * n + i + 1, (j + 1) * n + i + 1, (j + 1) * n + i) for j in range(rows) for i in range(columns)],
    )


def grid_holes(columns, rows, pitch_x, pitch_y, width, height, centre=(0, 0), radius=None):
    return [
        rounded_rectangle(
            width,
            height,
            height / 2 if radius is None else radius,
            4,
            (centre[0] + (i - (columns - 1) / 2) * pitch_x, centre[1] + (j - (rows - 1) / 2) * pitch_y),
        )
        for j in range(rows)
        for i in range(columns)
    ]
