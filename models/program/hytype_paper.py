import math

import hytype_measures as h
from flexible import flexible
from parts import group, material
from shapes import Mesh

ROWS = 140
LINE_RADIUS = h.PLATEN_RADIUS + h.PAPER_THICKNESS + 0.15
BAIL_ANGLE = 103.5
TAIL_ANGLE = 325
RISE = 72
RISE_RADIUS = 35


def paper(parent):
    whole = group('Paper', parent)
    sheet = flexible(whole, 'Sheet', sheet_mesh(0), 'paper')
    sheet.data.materials.append(material('picture:hytype-page:paper'))
    lay_page(sheet.data)
    return whole


def lay_page(data):
    uv = data.uv_layers['UVMap'].data
    for face in data.polygons:
        face.material_index = int(all(vertex % 4 < 2 for vertex in face.vertices))
        for loop in face.loop_indices:
            row, corner = divmod(data.loops[loop].vertex_index, 4)
            uv[loop].uv = (corner % 2, row / ROWS)


def sheet_line(fed):
    foot = fed - h.PAPER_LENGTH
    return [path_point(foot + h.PAPER_LENGTH * row / ROWS)[0] for row in range(ROWS + 1)]


def sheet_mesh(fed):
    middle = (h.PAPER_CENTRE_COLUMN - h.MIDDLE_COLUMN) * h.COLUMN_PITCH
    left, right = middle - h.PAPER_WIDTH / 2, middle + h.PAPER_WIDTH / 2
    foot, vertices = fed - h.PAPER_LENGTH, []
    for row in range(ROWS + 1):
        (y, z), (away_y, away_z) = path_point(foot + h.PAPER_LENGTH * row / ROWS)
        back = (y - away_y * h.PAPER_THICKNESS, z - away_z * h.PAPER_THICKNESS)
        vertices += [(x, *place) for place in ((y, z), back) for x in (left, right)]
    faces = [(1, 0, 2, 3)]
    for row in range(ROWS):
        a, b = 4 * row, 4 * (row + 1)
        faces += [
            (a, a + 1, b + 1, b),
            (a + 3, a + 2, b + 2, b + 3),
            (a + 1, a + 3, b + 3, b + 1),
            (a + 2, a, b, b + 2),
        ]
    last = 4 * ROWS
    faces.append((last, last + 1, last + 3, last + 2))
    return Mesh(vertices, faces)


def path_point(beyond_print_line):
    if beyond_print_line < 0:
        return below_the_line(-beyond_print_line)
    return above_the_line(beyond_print_line)


def below_the_line(distance):
    wrapped = LINE_RADIUS * math.radians(TAIL_ANGLE - h.HAMMER_ANGLE)
    if distance <= wrapped:
        return on_platen(h.HAMMER_ANGLE + math.degrees(distance / LINE_RADIUS))
    place, away = on_platen(TAIL_ANGLE)
    return ahead(place, (-away[1], away[0]), distance - wrapped), away


def above_the_line(distance):
    wrapped = LINE_RADIUS * math.radians(h.HAMMER_ANGLE - BAIL_ANGLE)
    if distance <= wrapped:
        return on_platen(h.HAMMER_ANGLE - math.degrees(distance / LINE_RADIUS))
    (y, z), _ = on_platen(BAIL_ANGLE)
    start = math.radians(BAIL_ANGLE - 90)
    centre = ahead((y, z), (-math.sin(start), math.cos(start)), RISE_RADIUS)
    turned = min(start + (distance - wrapped) / RISE_RADIUS, math.radians(RISE))
    away = (-math.sin(turned), math.cos(turned))
    place = ahead(centre, away, -RISE_RADIUS)
    straight = distance - wrapped - (turned - start) * RISE_RADIUS
    return ahead(place, (math.cos(turned), math.sin(turned)), straight), away


def on_platen(degrees):
    away = (math.cos(math.radians(degrees)), math.sin(math.radians(degrees)))
    return ahead(h.PLATEN_AXIS, away, LINE_RADIUS), away


def ahead(place, direction, distance):
    return place[0] + direction[0] * distance, place[1] + direction[1] * distance
