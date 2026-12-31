import hytype_measures as h
from parts import group, lettering, part
from shapes import box, circle, front_plate, side_plate

HALF = h.COVER_HALF_WIDTH
INNER = HALF - 0.6
TOP = h.COVER_TOP
SKIN = 2.4
SEAM = 119.5
FRONT_EDGE = 6
BACK_CURVE = ((318, TOP), (334, 197), (343, 183), (349, 140), (h.COVER_BACK, 79), (h.COVER_BACK, 65))
BELLY = ((307, 29), (230, 13), (150, h.COVER_BOTTOM), (70, 11), (0, 20), (h.COVER_FRONT, 45), (h.COVER_FRONT, 63))


def cover(parent):
    whole = group('Cover', parent)
    side = [(FRONT_EDGE, TOP), *BACK_CURVE, *BELLY]
    for left in (-HALF, INNER):
        plate = side_plate(side, left, left + 0.6, [circle(12, 32, h.PLATEN_AXIS)])
        part(whole, 'Cover side', plate, 'cream')
    openings = [
        box(-234, 234, 123, 209, TOP - 9, TOP + 9),
        box(232, 248, 214, 246, TOP - 9, TOP + 9),
        *(box(x - 9, x + 9, 128, 171, TOP - 9, TOP + 9) for x in (-287, 287)),
    ]
    part(whole, 'Cover back', skin([(SEAM + 0.5, TOP), *BACK_CURVE, (341, 56.2)]), 'cream', carve=openings)
    ledge = [(9, 116), (h.COVER_FRONT, 63), (h.COVER_FRONT, 45), (-5, 22.9)]
    part(whole, 'Cover ledge', skin(ledge, inwards=1), 'cream')
    lid(group('Cover lid', whole))
    return whole


def lid(whole):
    part(whole, 'Lid', skin([(8, 116.6), (FRONT_EDGE, TOP), (SEAM, TOP)]), 'cream')
    badge(whole)


def badge(whole):
    part(whole, 'Cover badge', box(-214, -172, 4.6, 6.6, 136, 147), 'badge metal', 0.3)
    mark = front_plate([(-212, 141.5), (-205, 137.5), (-205, 145.5)], 4.4, 4.7)
    part(whole, 'Cover badge mark', mark, 'button orange')
    lettering(whole, 'Cover badge name', 'Diablo', 'legend dark', 7, (-188, 4.5, 141.5), (90, 0, 0))


def skin(line, inwards=-1):
    inner = [offset(line, i, inwards * SKIN) for i in range(len(line))]
    return side_plate([*line, *reversed(inner)], -INNER, INNER)


def offset(line, i, distance):
    before = left_of(line[max(i - 1, 0)], line[max(i, 1)])
    after = left_of(line[min(i, len(line) - 2)], line[min(i + 1, len(line) - 1)])
    share = distance / (1 + before[0] * after[0] + before[1] * after[1])
    return line[i][0] + (before[0] + after[0]) * share, line[i][1] + (before[1] + after[1]) * share


def left_of(start, end):
    y, z = end[0] - start[0], end[1] - start[1]
    length = (y * y + z * z) ** 0.5
    return -z / length, y / length
