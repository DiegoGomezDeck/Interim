import diablo_inside
import measures as m
from parts import front_picture, group, lettering, only_plain, part
from shapes import box, front_plate, rectangle, rounded_rectangle, side_plate

FRONT = m.DIABLO_FRONT
OUTER, INNER = 231, 208.5
TOP, BOTTOM = 537, 396


def drive(parent):
    whole = group('Diablo 31', parent)
    front(group('Diablo front', whole))
    diablo_inside.inside(whole)
    return whole


def front(whole):
    for sign in (-1, 1):
        ear(whole, sign)
    door(group('Diablo door', whole))
    controls(group('Diablo controls', whole))
    part(
        whole,
        'Diablo flange left',
        front_plate(rectangle(-241, -OUTER + 24, m.DIABLO_BOTTOM + 4, 540), 8, 14, flange_holes(-236)),
        'steel',
    )
    part(
        whole,
        'Diablo flange right',
        front_plate(rectangle(OUTER - 24, 241, m.DIABLO_BOTTOM + 4, 540), 8, 14, flange_holes(236)),
        'steel',
    )


def flange_holes(x):
    return [rounded_rectangle(8, 6, 3, 3, (x, z)) for z in (392, 453, 514)]


def ear(whole, sign):
    profile = [(FRONT, BOTTOM), (8, BOTTOM), (8, TOP + 3), (FRONT + 4, TOP), (FRONT, TOP - 1)]
    name = 'left' if sign < 0 else 'right'
    shell = side_plate(profile, -OUTER, -INNER)
    part(whole, f'Diablo ear {name}', shell if sign < 0 else shell.mirrored(), 'ear metal', 0.8)


def door(whole):
    half = 207
    glass = [(FRONT + 2, 461), (FRONT + 2, 495), (-20, 534), (-17, 532), (FRONT + 5, 493), (FRONT + 5, 461)]
    part(whole, 'Door glass', side_plate(glass, -half + 4, half - 4), 'glass')
    part(
        whole,
        'Door bottom bar',
        box(-half + 3, half - 3, FRONT - 1.5, FRONT + 9, 446, 463),
        'aluminium',
        0.7,
        [front_picture('door-bar', -half, half, 446, 463)],
    )
    part(
        whole,
        'Door upper bar',
        box(-half + 3, half - 3, FRONT - 1.5, FRONT + 9, 527, 539),
        'aluminium',
        0.7,
        [front_picture('door-bar', -half, half, 527, 539)],
    )
    part(whole, 'Door rear bar', box(-half + 3, half - 3, -22, 2, 531, 538), 'aluminium', 0.7)
    for x in (-half, half - 3):
        cheek = [(FRONT - 1, 446), (FRONT - 1, 539), (2, 539), (2, 520), (-30, 446)]
        part(whole, 'Door cheek', side_plate(cheek, x, x + 3), 'aluminium', 0.5)
    receiver(whole)


def receiver(whole):
    half = 200
    part(whole, 'Receiver sill', box(-half, half, FRONT + 10, FRONT + 40, 444, 447), 'panel black')
    part(whole, 'Receiver back', box(-half, half, 4, 8, 400, 446), 'void')


def controls(whole):
    part(whole, 'Control panel', box(-INNER + 0.5, INNER - 0.5, FRONT + 5, FRONT + 9, 400, 446.5), 'panel black')
    lip = [(FRONT - 7, 396), (FRONT - 7, 398.5), (FRONT + 6, 403), (FRONT + 9, 403), (FRONT + 9, 396)]
    part(whole, 'Control lip', side_plate(lip, -INNER + 0.5, INNER - 0.5), 'aluminium', 0.5)
    for name, x in (('white', 115.5), ('yellow', 138), ('orange', 161.5), ('red', 184.5)):
        part(whole, f'Button {name}', box(x - 7.7, x + 7.7, FRONT - 4, FRONT + 6, 412, 431), f'button {name}', 1.2)
    rocker = [(FRONT + 5, 414), (FRONT + 5, 427), (FRONT - 1, 427), (FRONT - 2.5, 420), (FRONT - 1, 414)]
    part(whole, 'Load run switch', side_plate(rocker, -181, -165.5), 'button white', 0.8)
    paddle = [(FRONT + 5, 417), (FRONT + 5, 427), (FRONT - 5, 426), (FRONT - 5, 418)]
    part(whole, 'Load run lever', side_plate(paddle, -166, -151), 'button white', 1)
    part(
        whole,
        'Diablo badge',
        box(-133, -79, FRONT + 3.4, FRONT + 5.2, 413, 425),
        'badge metal',
        0.3,
        [front_picture('diablo-badge', -133, -79, 413, 425)],
    )
    only_plain(lettering(whole, 'Diablo name', 'Diablo', 'legend dark', 8, (-99, FRONT + 3.3, 419), (90, 0, 0)))
    mark = front_plate([(-131, 419), (-124, 414.5), (-124, 423.5)], FRONT + 3.2, FRONT + 3.5)
    only_plain(part(whole, 'Diablo mark', mark, 'button orange'))
    labels = (('LOAD', -181), ('RUN', -153), ('LOAD', 115.5), ('READY', 138), ('CHECK', 161.5), ('POWER', 184.5))
    for text, x in labels:
        lettering(whole, f'Label {text}', text, 'legend dark', 4, (x, FRONT - 0.4, 401), (19, 0, 0))
