import dover_measures as d
from dover_paper import delivered_sheets, down_the_tray, moving_sheet, paper_stack
from parts import group, part
from shapes import box, cylinder, front_plate, frustum, grid_holes, rectangle, rounded_rectangle, side_plate

HALF = d.HALF_WIDTH
WALL = 3
SLOT = rectangle(d.PAPER_MIDDLE - 155, d.PAPER_MIDDLE + 155, d.EXIT_HEIGHT - 28, d.EXIT_HEIGHT + 28)
FEED_MOUTH = rectangle(d.PAPER_MIDDLE - 170, d.PAPER_MIDDLE + 170, d.FEED_LEVEL - 12, d.FEED_LEVEL + 50)


def dover():
    whole = group('Xerox Dover')
    body(whole)
    casters(whole)
    front_doors(whole)
    top_covers(whole)
    paper_feeder(whole)
    receiving_tray(whole)
    paper_stack(whole)
    delivered_sheets(whole)
    moving_sheet(whole)
    return whole


def body(parent):
    whole = group('Body', parent)
    front_frame(whole)
    low, high = d.FRAME_BOTTOM, d.FRAME_TOP
    side = rectangle(d.FRONT_FRAME_DEPTH + 1.5, d.DEPTH - 90, low, high)
    part(whole, 'Right side cover', side_plate(side, HALF - WALL, HALF, [FEED_MOUTH]), 'dover light', 0.8)
    part(whole, 'Left side cover', side_plate(side, -HALF, -HALF + WALL, [SLOT]), 'dover light', 0.8)
    for left in (-HALF, HALF - WALL):
        corner = side_plate(rectangle(d.DEPTH - 88.5, d.DEPTH, low, high), left, left + WALL)
        part(whole, 'Rear corner', corner, 'dover light', 0.8)
    part(whole, 'Side cover lock', cylinder('x', (HALF, 300, 915), 4, 9), 'chrome', 0.8)
    part(whole, 'Floor of the frame', box(-HALF + 4, HALF - 4, 4, d.DEPTH - 4, low, low + 4), 'dover dark')
    part(whole, 'Inside', box(-420, 560, 60, d.DEPTH - 40, low + 5, high - 5), 'void')
    rear(whole)
    plinth(whole)
    return whole


def front_frame(whole):
    low, high = d.FRAME_BOTTOM, d.FRAME_TOP
    opening = rectangle(-HALF + 16, HALF - 16, low + 9, high - 9)
    part(whole, 'Front frame', front_plate(rectangle(-HALF, HALF, low, high), 0, 14, [opening]), 'dover light', 0.8)
    for left in (-HALF, HALF - WALL):
        cheek = side_plate(rectangle(14.5, d.FRONT_FRAME_DEPTH, low, high), left, left + WALL)
        part(whole, 'Front frame side', cheek, 'dover light', 0.4)
    for z in (low + 9, high - 31):
        part(whole, 'Grille shadow', box(-HALF + 17, HALF - 17, 10, 13, z + 1, z + 21), 'void')
        for rail in (z + 1, z + 15):
            part(whole, 'Grille rail', box(-HALF + 17, HALF - 17, 1.5, 9, rail, rail + 6), 'aluminium', 0.6)


def rear(whole):
    low, high, y = d.FRAME_BOTTOM + 3, d.FRAME_TOP - 3, d.DEPTH
    for name, x0, x1, vents_x in (('left', -HALF + 5, 0, -430), ('right', 2, HALF - 5, 430)):
        vents = grid_holes(4, 9, 78, 16, 62, 7, (vents_x, 760), 3)
        fan = grid_holes(1, 9, 1, 16, 130, 7, (vents_x, 520), 3)
        door = front_plate(rectangle(x0, x1, low, high), y - 4, y, [*vents, *fan])
        part(whole, f'Rear door {name}', door, 'dover light')
    part(whole, 'Rear shade', box(-HALF + 10, HALF - 10, y - 9, y - 6, low, high), 'void')


def plinth(whole):
    front, back = d.PLINTH_FRONT, d.DEPTH - 6
    low, high = d.PLINTH_BOTTOM, d.FRAME_BOTTOM - 1
    part(whole, 'Plinth', box(-HALF + 14, HALF - 14, front, back, low, high), 'dover dark', 2)
    vents = front_plate(rounded_rectangle(330, 150, 4, 3, (-330, 230)), back + 0.2, back + 1.5)
    part(whole, 'Plinth rear plate', vents, 'dover grey')


def casters(parent):
    whole = group('Casters', parent)
    radius = d.CASTER_DIAMETER / 2
    for x in d.CASTERS_X:
        for y in d.CASTERS_Y:
            part(whole, 'Caster wheel', cylinder('x', (x - 14, y, radius), 28, radius, 40), 'rubber', 3)
            for side in (-20, 16):
                fork = [(y - 9, radius - 8), (y + 9, radius - 8), (y + 22, 88), (y - 22, 88)]
                part(whole, 'Caster fork', side_plate(fork, x + side, x + side + 4), 'steel', 0.6)
            part(whole, 'Caster plate', box(x - 24, x + 24, y - 26, y + 26, 88, d.PLINTH_BOTTOM - 0.5), 'steel', 0.6)
    return whole


def front_doors(parent):
    whole = group('Front doors', parent)
    low, high = d.FRAME_BOTTOM + 32, d.FRAME_TOP - 33
    for name, x0, x1 in (('left', -HALF + 18, -1.2), ('right', 1.2, HALF - 18)):
        part(whole, f'Front door {name}', box(x0, x1, 2, 9, low, high), 'dover blue', 1)
    return whole


def top_covers(parent):
    whole = group('Top covers', parent)
    low, top, back = d.FRAME_TOP + 1.5, d.LID_TOP, d.DEPTH
    lip = [(-1, low), (-1, 984), (-5, 987), (-5, 1012), (3, top)]
    flat = [*lip, (back - 10, top), (back, top - 8), (back, low)]
    part(whole, 'Left top cover', side_plate(flat, -HALF, d.COVER_SEAM - 1), 'dover grey', 1.5)
    hood = [*lip, (650, top), (718, d.HEIGHT), (back - 8, d.HEIGHT), (back, d.HEIGHT - 8), (back, low)]
    part(whole, 'Right top cover', side_plate(hood, d.COVER_SEAM + 1, HALF), 'dover grey', 1.5)
    part(whole, 'Cover latch', cylinder('x', (HALF, 45, 985), 3, 6), 'steel', 0.6)
    control_panel(whole)
    return whole


def control_panel(whole):
    slope = 26.57
    panel = group('Control panel', whole, (414, 684, (d.LID_TOP + d.HEIGHT) / 2), tilt=slope)
    part(panel, 'Panel window', box(-148, 148, -25, 25, 0.3, 1.6), 'panel black', 0.5)
    part(panel, 'Print switch', box(92, 122, -11, 9, 1.8, 7), 'button orange', 1.5)
    for x in (-60, -30, 0):
        part(panel, 'Indicator', box(x - 10, x + 10, -5, 5, 1.8, 2.3), 'lamp green', 0.2)
    for x in (-275, -245):
        part(panel, 'Panel screw', frustum([(5, 0.2), (5, 1.4), (4, 2)], 20).moved(x), 'steel')


def paper_feeder(parent):
    whole = group('Paper feeder', parent)
    start, end = HALF + 1, d.FEEDER_END
    front, back = d.FEEDER_FRONT, d.FEEDER_BACK
    low, top = d.FEEDER_BOTTOM, d.FEEDER_TOP
    part(whole, 'Feeder front', box(start, end, front, front + 22, low, top - 0.5), 'dover light', 2)
    part(whole, 'Feeder rear wall', box(start, end, back - 22, back, low, top - 0.5), 'dover light', 2)
    part(whole, 'Feeder top', box(start + 26, end, front + 22.5, back - 22.5, top - 66, top), 'dover light', 2)
    part(whole, 'Feeder gap', box(start, start + 25, front + 22.5, back - 22.5, top - 30, top - 22), 'void')
    part(whole, 'Feeder floor', box(start, end - 4, front + 22.5, back - 22.5, low, low + 14), 'black', 1)
    sniffers(whole)
    paper_guides(whole)
    gear_case(whole)
    return whole


def sniffers(whole):
    start, end = HALF + 4, d.FEEDER_END
    part(whole, 'Sensing bar', box(end - 26, end - 12, 122, 635, 492, 512), 'pedestal', 1.5)
    part(whole, 'Sniffer tube', cylinder('y', (start + 26, 200, 494), 324, 9), 'steel', 1)
    for y in (230, 296, 362, 428, 494):
        part(whole, 'Sniffer', frustum([(5, 0), (7, 5), (4, 12), (4, 24)], 20).moved(start + 26, y, 465), 'rubber')


def paper_guides(whole):
    half = d.SHEET_LENGTH / 2
    for side in (-1, 1):
        y = d.PAPER_MIDDLE + side * (half + 9)
        guide = box(d.FEEDER_END - 60, d.FEEDER_END - 20, y - 5, y + 5, 330, 491)
        part(whole, 'Paper guide', guide, 'pedestal', 1.5)
    for y in (d.PAPER_MIDDLE - 190, d.PAPER_MIDDLE + 190):
        part(whole, 'Lift column', box(HALF + 30, HALF + 48, y - 9, y + 9, 85, 480), 'steel', 0.8)


def gear_case(whole):
    start, end = HALF + 1, d.FEEDER_END
    part(whole, 'Feeder gear case', box(start, end, d.FEEDER_BACK + 1, d.DEPTH, 310, d.FEEDER_TOP), 'dover light', 2)
    knob = frustum([(15, 0), (15, 6), (11, 8), (11, 30), (9, 34)], 32)
    part(whole, 'Paper length control', knob.moved(end - 90, 735, d.FEEDER_TOP), 'black', smooth=40)
    part(whole, 'Paper length lever', box(end - 135, end - 103, 730, 740, d.FEEDER_TOP + 4, d.FEEDER_TOP + 12), 'pedestal', 1)


def receiving_tray(parent):
    whole = group('Receiving tray', parent)
    half, thick = d.TRAY_LENGTH / 2, d.TRAY_PANEL
    tray_panel(whole, 'front', d.PAPER_MIDDLE - half - thick, d.PAPER_MIDDLE - half, -1)
    tray_panel(whole, 'rear', d.PAPER_MIDDLE + half, d.PAPER_MIDDLE + half + thick, 1)
    start, end = d.PAPER_MIDDLE - half + 1, d.PAPER_MIDDLE + half - 1
    middle = (d.PAPER_MIDDLE - d.TRAY_NOTCH / 2, d.PAPER_MIDDLE + d.TRAY_NOTCH / 2)
    notch = box(-d.TRAY_END - 1, -d.TRAY_END + 40, *middle, d.TRAY_BOTTOM, d.TRAY_BOTTOM + 150)
    part(whole, 'Spring loaded bottom', front_plate(tray_bottom(), start, end), 'dover light', carve=[notch])
    for z in (750, 785):
        part(whole, 'Tray bar', box(-HALF - 3, -HALF - 0.6, start, end, z - 9, z + 9), 'steel', 0.6)
    return whole


def tray_panel(whole, name, start, end, outside):
    width, height = d.TRAY_WIDTH - 1, d.TRAY_TOP - d.TRAY_BOTTOM
    middle = (-(HALF + 1 + d.TRAY_END) / 2, (d.TRAY_TOP + d.TRAY_BOTTOM) / 2)
    edge = rounded_rectangle(width, height, 16, 6, middle)
    recess = rounded_rectangle(width - 18, height - 18, 8, 6, middle)
    face = (start, start + 4) if outside < 0 else (end - 4, end)
    core = (start + 4, end) if outside < 0 else (start, end - 4)
    part(whole, f'Tray panel {name}', front_plate(edge, *core), 'dover light', 0.6)
    part(whole, f'Tray panel rim {name}', front_plate(edge, *face, [recess]), 'dover light', 0.6)


def tray_bottom():
    outside = -d.TRAY_END + 1.5
    top, foot = down_the_tray(0, -0.5), down_the_tray(d.SHEET_WIDTH + d.TRAY_ROOM, -0.5)
    under, end = down_the_tray(d.SHEET_WIDTH + d.TRAY_ROOM, -3), down_the_tray(0, -3)
    lip = d.TRAY_BOTTOM + d.TRAY_CLEARANCE + d.TRAY_LIP
    return [top, foot, (foot[0], lip), (outside, lip), (outside, under[1]), under, end]
