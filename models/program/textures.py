import math
import pathlib
import zlib

import cv2
import numpy as np
from PIL import Image, ImageDraw, ImageFont

import measures as m
from palette import PAINTS

BOARD_TITLES = {
    'board-trident': 'ALTO TRIDENT DISK INTERFACE',
    'board-disk-interface': 'ALTO II DISK INTERFACE',
    'board-cram': 'ALTO II CRAM BOARD (EXT MEM)',
    'board-control': 'ALTO II CONTROL BOARD (2K)',
    'board-disk-controller': 'DIABLO DISC CONTROLLER',
}
BOARD_GREENS = {'board-disk-controller': '#5b7a35', 'board-cram': '#3d6650'}
BOARD_SCALE = 8
SOLDER = '#b9b7a6'
WEAR = 0.42


def chance(name):
    return np.random.default_rng(zlib.crc32(name.encode()))


def rgb(code):
    return np.array([int(code[i : i + 2], 16) for i in (1, 3, 5)], float)


def clouds(random, height, width, size, stretch=(1, 1)):
    down, across = np.fft.fftfreq(height)[:, None] * size * stretch[0], np.fft.fftfreq(width)[None] * size * stretch[1]
    field = np.fft.ifft2(np.fft.fft2(random.normal(size=(height, width))) * np.exp(-18 * (down**2 + across**2))).real
    return (field - field.mean()) / field.std()


def plain(colour, height, width):
    return np.ones((height, width, 1)) * rgb(colour)


def lighter(picture, field):
    return picture * (1 + field[..., None])


def stained(picture, colour, amount):
    amount = np.clip(amount, 0, 1)[..., None]
    return picture * (1 - amount) + rgb(colour) * amount


def worn(picture, colour, amount):
    return stained(picture, colour, np.clip(amount, 0, 1) * WEAR)


def save(folder, name, picture):
    Image.fromarray(np.clip(picture, 0, 255).astype(np.uint8)).save(folder / f'{name}.jpg', quality=90)


def drawn(picture):
    return Image.fromarray(np.clip(picture, 0, 255).astype(np.uint8))


def lines(random, height, width, count, length, angle, spread, thickness=1):
    layer = np.zeros((height, width), np.float32)
    for _ in range(count):
        x, y = random.uniform(0, width), random.uniform(0, height)
        turn, long = math.radians(random.normal(angle, spread)), random.exponential(length)
        mark = np.zeros_like(layer)
        end = (int(x + long * math.cos(turn)), int(y + long * math.sin(turn)))
        cv2.line(mark, (int(x), int(y)), end, float(random.uniform(0.3, 1)), thickness, cv2.LINE_AA)
        layer = np.maximum(layer, mark)
    return layer


def edges(height, width, reach):
    y, x = np.mgrid[:height, :width]
    return np.exp(-np.minimum.reduce([x, y, width - 1 - x, height - 1 - y]) / reach)


def around(height, width, boxes, reach):
    outside = np.ones((height, width), np.uint8)
    for x0, y0, x1, y1 in boxes:
        outside[max(0, int(y0)) : int(y1), max(0, int(x0)) : int(x1)] = 0
    return np.exp(-cv2.distanceTransform(outside, cv2.DIST_L2, 5) / reach)


def paint_film(random, colour, height, width, grain=0.006, blotches=0.01):
    peel = clouds(random, height, width, 6) * grain
    return lighter(plain(colour, height, width), peel + clouds(random, height, width, 140) * blotches)


def bezel(random):
    return lighter(
        plain(PAINTS['bezel'].colour, 256, 512),
        clouds(random, 256, 512, 3) * 0.05 + clouds(random, 256, 512, 90) * 0.03,
    )


def cabinet_paint(random):
    return paint_film(random, PAINTS['cabinet'].colour, 1024, 1024)


def cream_plastic(random):
    film = paint_film(random, PAINTS['cream'].colour, 1024, 1024, 0.006, 0.006)
    return stained(film, '#d8c795', 0.05 + clouds(random, 1024, 1024, 260) * 0.05)


def dover_paint(paint):
    return lambda random: paint_film(random, PAINTS[paint].colour, 512, 512, 0.008, 0.012)


def zinc_chromate(random):
    size = 1024
    sheet = lighter(
        plain(PAINTS['zinc'].colour, size, size),
        clouds(random, size, size, 4) * 0.012 + clouds(random, size, size, 220) * 0.035,
    )
    for colour, amount, spread in (('#c98f5a', 0.16, 150), ('#8f9a4e', 0.18, 190), ('#c9b46e', 0.2, 90)):
        sheet = stained(sheet, colour, clouds(random, size, size, spread) * amount)
    return sheet


def brushed(random, height, width):
    grain = clouds(random, height, width, 1.5, (1, 160)) * 0.009 + clouds(random, height, width, 3, (1, 500)) * 0.008
    return lighter(plain(PAINTS['aluminium'].colour, height, width), grain)


def cabinet_side(random):
    scale = 3
    height, width = m.CABINET_HEIGHT * scale, m.CABINET_DEPTH * scale
    side = paint_film(random, PAINTS['cabinet'].colour, height, width, 0.008, 0.014)
    x, y = (m.CABINET_DEPTH - m.HANDLE_Y) * scale, (m.CABINET_HEIGHT - m.HANDLE_Z) * scale
    hole = [
        (
            x - m.HANDLE_WIDTH * scale / 2,
            y - m.HANDLE_HEIGHT * scale / 2,
            x + m.HANDLE_WIDTH * scale / 2,
            y + m.HANDLE_HEIGHT * scale / 2,
        )
    ]
    patches = np.clip(clouds(random, height, width, 420) * 0.5 + 0.4, 0, 1)
    side = worn(side, '#8d7d68', around(height, width, hole, 70) * 0.28 * patches)
    side = worn(
        side, '#7f7262', edges(height, width, 40) * 0.3 * np.clip(clouds(random, height, width, 160) * 0.4 + 0.6, 0, 1)
    )
    wiped = np.clip(clouds(random, height, width, 260, (1, 3)), 0, 2)
    side = worn(
        side,
        '#e3dccf',
        cv2.GaussianBlur(lines(random, height, width, 26, 700, -24, 7, 46), (0, 0), 24) * 0.16 + wiped * 0.035,
    )
    side = worn(side, '#a08f7a', np.clip(clouds(random, height, width, 330) - 0.6, 0, 2) * 0.12)
    floor = np.exp(-(height - np.mgrid[:height, :width][0]) / 150)
    side = worn(side, '#6d6052', floor * 0.22 * np.clip(clouds(random, height, width, 120, (2, 0.6)) * 0.5 + 0.5, 0, 1))
    side = worn(side, '#6e6458', lines(random, height, width, 34, 60, 4, 30) * 0.35)
    return worn(side, '#efe9dd', lines(random, height, width, 40, 90, -10, 40) * 0.4)


def slot_boxes(scale):
    left, top = -m.PANEL_WIDTH / 2, m.PANEL_TOP
    return [
        (
            (m.SLOT_CENTRE_X + (i - 2.5) * m.SLOT_PITCH_X - m.SLOT_WIDTH / 2 - left) * scale,
            (top - m.SLOT_BOTTOM_Z - j * m.SLOT_PITCH_Z - m.SLOT_HEIGHT / 2) * scale,
            (m.SLOT_CENTRE_X + (i - 2.5) * m.SLOT_PITCH_X + m.SLOT_WIDTH / 2 - left) * scale,
            (top - m.SLOT_BOTTOM_Z - j * m.SLOT_PITCH_Z + m.SLOT_HEIGHT / 2) * scale,
        )
        for i in range(6)
        for j in range(13)
    ]


def front_panel(random):
    scale = 4
    height, width = (m.PANEL_TOP - m.PANEL_BOTTOM) * scale, m.PANEL_WIDTH * scale
    panel = paint_film(random, PAINTS['cabinet'].colour, height, width, 0.008, 0.012)
    dust = np.clip(clouds(random, height, width, 260) * 0.5 + 0.6, 0, 1.4)
    panel = worn(panel, '#6f6457', around(height, width, slot_boxes(scale), 9) * 0.5 * dust)
    drips = cv2.GaussianBlur(np.roll(around(height, width, slot_boxes(scale), 5), 26, 0), (0, 0), 9)
    panel = worn(panel, '#857866', drips * 0.2 * dust)
    latches = [
        (
            (x + m.PANEL_WIDTH / 2 - 11) * scale,
            (m.PANEL_TOP - m.LATCH_Z - 22) * scale,
            (x + m.PANEL_WIDTH / 2 + 11) * scale,
            (m.PANEL_TOP - m.LATCH_Z + 22) * scale,
        )
        for x in (-m.LATCH_X, m.LATCH_X)
    ]
    panel = worn(
        panel,
        '#77695a',
        around(height, width, latches, 60) * 0.4 * np.clip(clouds(random, height, width, 60) * 0.4 + 0.6, 0, 1),
    )
    panel = worn(panel, '#75695b', edges(height, width, 26) * 0.32 * dust)
    return worn(panel, '#5f564b', lines(random, height, width, 30, 50, 90, 50) * 0.4)


def door_bar(random):
    bar = brushed(random, 80, 2400)
    bar = stained(bar, '#7d7c78', edges(80, 2400, 5) * 0.35)
    return stained(bar, '#e4e4e0', lines(random, 80, 2400, 40, 60, 3, 8) * 0.5)


def panel_latch(random):
    latch = brushed(random, 352, 176)
    return stained(latch, '#4c4a48', edges(352, 176, 9) * 0.75 + np.clip(clouds(random, 352, 176, 60), 0, 2) * 0.08)


def words(picture, centre, text, size, colour, stretch=1, bold=0, lean=0):
    face = ImageFont.load_default(size)
    left, top, right, bottom = face.getbbox(text, stroke_width=bold)
    mark = Image.new('L', (math.ceil(right - left) + 8 + round(lean * size), math.ceil(bottom - top) + 8))
    ImageDraw.Draw(mark).text((4 - left, 4 - top), text, 255, face, stroke_width=bold)
    mark = mark.transform(mark.size, Image.AFFINE, (1, lean, -lean * mark.height, 0, 1, 0), Image.BICUBIC)
    mark = mark.resize((round(mark.width * stretch), mark.height), Image.LANCZOS)
    corner = (round(centre[0] - mark.width / 2), round(centre[1] - mark.height / 2))
    picture.paste(Image.new('RGB', mark.size, colour), corner, mark)
    return picture


def xerox_badge(random):
    plate = lighter(plain(PAINTS['badge'].colour, 300, 840), clouds(random, 300, 840, 4) * 0.03)
    plate = stained(plate, '#aeb8bd', edges(300, 840, 9) * 0.8)
    return np.array(words(drawn(plate), (420, 150), 'XEROX', 170, '#dfe5e7', stretch=1.05, bold=6), float)


def diablo_badge(random):
    plate = lighter(plain('#3a2c25', 192, 864), clouds(random, 192, 864, 3, (1, 40)) * 0.06)
    picture = drawn(stained(plate, '#8a7a6c', edges(192, 864, 6) * 0.6))
    ImageDraw.Draw(picture).polygon([(30, 100), (118, 34), (118, 166)], '#d9552b')
    return np.array(words(picture, (500, 96), 'Diablo', 118, '#a59a90', stretch=1.35), float)


def paper(random, height, width, colour='#ddd5c4'):
    sheet = lighter(
        plain(colour, height, width),
        clouds(random, height, width, 3) * 0.012 + clouds(random, height, width, 90) * 0.02,
    )
    return stained(sheet, '#a8926c', edges(height, width, 10) * 0.3)


def new_page(random):
    return lighter(plain(PAINTS['paper'].colour, 1408, 1088), clouds(random, 1408, 1088, 3) * 0.006)


def keyset_labels(random):
    picture = drawn(paint_film(random, PAINTS['cream'].colour, 280, 2560))
    for i, word in enumerate(('COPY', 'UNDELETE', 'MOVE', 'DRAW', 'FINE')):
        slip = drawn(paper(random, 130, 330 if word != 'UNDELETE' else 390, '#d9cdbd'))
        words(slip, (slip.width / 2, 66), word, 68, '#a63a3a', lean=0.2)
        turned = slip.convert('RGBA').rotate(random.normal(0, 4), Image.BICUBIC, True)
        picture.paste(
            turned.convert('RGB'),
            (round(290 + i * 495 - turned.width / 2), round(150 - turned.height / 2)),
            turned.getchannel('A'),
        )
    return np.array(picture, float)


def base_rear(random):
    height, width = 520, 1800
    plate = lighter(
        plain('#201f22', height, width),
        clouds(random, height, width, 2.5) * 0.12 + clouds(random, height, width, 200) * 0.1,
    )
    return stained(
        plate,
        '#6d665c',
        np.clip(clouds(random, height, width, 130) * 0.05 + 0.03, 0, 1)
        + edges(height, width, 14) * 0.3
        + lines(random, height, width, 25, 60, 0, 60) * 0.3,
    )


def base_label(random):
    picture = drawn(paper(random, 220, 640, '#dcdac6'))
    pen = ImageDraw.Draw(picture)
    for row in range(4):
        x = 34
        while x < 560 - 90 * (row == 3):
            wide = random.integers(20, 80)
            pen.rectangle((x, 40 + row * 40, x + wide, 52 + row * 40), '#6f6d64')
            x += wide + 14
    return cv2.GaussianBlur(np.array(picture, float), (0, 0), 2.2)


def backplane(random):
    height, width = 1752, 1080
    plate = lighter(
        plain('#a7a49c', height, width),
        clouds(random, height, width, 2, (1, 60)) * 0.02 + clouds(random, height, width, 240) * 0.05,
    )
    field = (36, 120, 1020, 1716)
    plate[field[1] : field[3], field[0] : field[2]] = lighter(
        plain('#6b5c45', field[3] - field[1], field[2] - field[0]),
        clouds(random, field[3] - field[1], field[2] - field[0], 5) * 0.12,
    )
    picture = drawn(plate)
    pen = ImageDraw.Draw(picture)
    rows = [y + side for y in np.linspace(150, 1690, 21) for side in (-15, 15)]
    columns = np.linspace(108, 900, 34)
    for y in rows:
        for x in columns:
            pen.line((x - 9, y + 12, x + 3, y - 8), '#c0a262', 4)
            pen.ellipse((x - 3, y - 12, x + 9, y), '#e2cf98')
    for _ in range(900):
        row, x = int(random.integers(len(rows) - 6)), float(random.choice(columns))
        drop, shift = int(random.choice([1, 1, 1, 2, 2, 4])), float(random.normal(0, 9))
        colour = ('#3f74c8', '#2f5fb0', '#5b8fdc')[int(random.integers(3))] if random.random() < 0.9 else '#b8323a'
        pen.line(
            [(x, rows[row]), (x + shift, (rows[row] + rows[row + drop]) / 2), (x + shift * 0.5, rows[row + drop])],
            colour,
            4,
            'curve',
        )
    for y in (360, 640, 700, 1010, 1330):
        for lane in range(9):
            start, end = sorted(random.uniform(120, 900, 2))
            pen.line(
                [(start, y + lane * 5), ((start + end) / 2, y + lane * 5 + random.normal(0, 8)), (end, y + lane * 5)],
                '#3b6fc4',
                4,
                'curve',
            )
    for i in range(21):
        words(picture, (980, 150 + i * 77), f'J{i + 1}', 24, '#2b2a28')
    return np.array(picture, float)


def board(random, name, layout):
    height, width = 168 * BOARD_SCALE, 250 * BOARD_SCALE
    green = rgb(BOARD_GREENS.get(name, '#2f5744'))
    shades = clouds(random, height, width, 5) * 0.03 + clouds(random, height, width, 300) * 0.1
    picture = drawn(lighter(np.ones((height, width, 1)) * green, shades))
    pen = ImageDraw.Draw(picture)
    traces(pen, random, layout, tuple(np.clip(green * 1.35 + 8, 0, 255).astype(int)))
    for x, y, length, _, body in layout:
        place = x * BOARD_SCALE, height - y * BOARD_SCALE, length * BOARD_SCALE / 2
        socket(pen, *place, tuple((green * 0.62).astype(int)))
        resistor(pen, random, place[0] + random.uniform(-20, 20), place[1] + 64)
        number = f'U{int(random.integers(1, 99))}'
        words(picture, (place[0] - place[2] + 30, place[1] - 62), number, 17, '#d9dccb')
        chip_top(picture, pen, random, *place, body)
    for y in (5, 163):
        screw_hole(pen, 5 * BOARD_SCALE, y * BOARD_SCALE)
    for y in range(40, height - 40, 20):
        for x in (width - 14, width - 34):
            dot(pen, x, y, 5, SOLDER)
    words(picture, (width * 0.42, 3.6 * BOARD_SCALE), BOARD_TITLES[name], 36, '#e4e5d8')
    dust = np.clip(clouds(random, height, width, 220) * 0.05 + 0.03, 0, 1)
    return stained(np.array(picture, float), '#8a7f68', dust)


def traces(pen, random, layout, colour):
    k, (width, height) = BOARD_SCALE, pen.im.size
    for y in np.arange(8, 160, 1.27) * k:
        x = random.uniform(8, 30) * k
        while x < width - 90:
            run, step = random.exponential(30) * k, random.choice([-1.27, 0, 1.27]) * k
            end = min(x + run, width - 60)
            pen.line([(x, y), (end, y), (end + abs(step), y + step)], colour, 3)
            dot(pen, end + abs(step), y + step, 5, SOLDER)
            x = end + random.uniform(4, 24) * k
    for x in sorted({round(chip[0] + chip[2] / 2 + 4) for chip in layout}):
        for lane in range(3):
            pen.line((x * k + lane * 10, 9 * k, x * k + lane * 10, height - 9 * k), colour, 4)


def socket(pen, x, y, half, shadow):
    pen.rectangle((x - half - 10, y - 44, x + half + 10, y + 44), shadow)
    pitch = 2.54 * BOARD_SCALE
    for i in range(int(2 * half / pitch)):
        for side in (-1, 1):
            dot(pen, x - half + (i + 0.7) * pitch, y + side * 50, 6, SOLDER)


def screw_hole(pen, x, y):
    pen.rounded_rectangle((x - 34, y - 34, x + 34, y + 34), 12, '#b08a3e')
    dot(pen, x, y, 14, '#d8d6cc')


def dot(pen, x, y, radius, colour):
    pen.ellipse((x - radius, y - radius, x + radius, y + radius), colour)


def resistor(pen, random, x, y):
    pen.line((x - 34, y, x + 34, y), '#c9c5b5', 3)
    pen.rounded_rectangle((x - 17, y - 6, x + 17, y + 6), 5, '#b5835a')
    for i in range(3):
        band = ('#8c2a22', '#c27a1f', '#3a2a22', '#7a3f8c')[int(random.integers(4))]
        pen.line((x - 9 + i * 8, y - 6, x - 9 + i * 8, y + 6), band, 3)


def chip_top(picture, pen, random, x, y, half, body):
    if body == 'label':
        pen.rectangle((x - half, y - 27, x + half, y + 27), '#2a2622')
        pen.rectangle((x - half * 0.72, y - 21, x + half * 0.72, y + 21), '#e5dcc8')
        words(picture, (x, y), f'{int(random.integers(50, 78))}X.3', 27, '#4a4036', lean=0.2)
        return
    pen.rectangle((x - half, y - 27, x + half, y + 27), ('#25211f', '#2c2724', '#201e1e')[int(random.integers(3))])
    pen.chord((x - half - 9, y - 9, x - half + 9, y + 9), -90, 90, '#121010')
    words(picture, (x, y - 8), f'SN74S{int(random.integers(100, 299))}N', 17, '#a5a099')
    words(picture, (x, y + 11), f'{int(random.integers(75, 80))}{int(random.integers(10, 52))}', 15, '#918c85')


def screen(screenshot):
    picture = np.array(Image.open(screenshot).convert('L').resize((1212, 1616), Image.LANCZOS), float) / 255
    glow = cv2.GaussianBlur(picture, (0, 0), 1.6) * 0.8 + cv2.GaussianBlur(picture, (0, 0), 14) * 0.2
    height, width = glow.shape
    y, x = np.mgrid[-1 : 1 : height * 1j, -1 : 1 : width * 1j]
    glow *= (1 - 0.22 * (x**2 + y**2) / 2) * (1 - 0.05 * (np.arange(height) % 2)[:, None])
    dark, bright = rgb('#1d2b33'), rgb('#cfe8f2')
    return dark + (bright - dark) * glow[..., None]


def make_all(folder, screenshot, layouts):
    folder = pathlib.Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    made = {
        'bezel': bezel,
        'cabinet-paint': cabinet_paint,
        'cream-plastic': cream_plastic,
        'zinc-chromate': zinc_chromate,
        'brushed-metal': lambda r: brushed(r, 256, 1024),
        'cabinet-side': cabinet_side,
        'front-panel': front_panel,
        'door-bar': door_bar,
        'panel-latch': panel_latch,
        'xerox-badge': xerox_badge,
        'diablo-badge': diablo_badge,
        'keyset-labels': keyset_labels,
        'base-rear': base_rear,
        'base-label': base_label,
        'backplane': backplane,
        'hytype-page': new_page,
        'dover-page': new_page,
        **{f'dover-{name}': dover_paint(f'dover {name}') for name in ('light', 'grey', 'dark', 'blue')},
    }
    for name, make in made.items():
        save(folder, name, make(chance(name)))
    save(folder, 'cabinet-side-right', cabinet_side(chance('cabinet-side-right'))[:, ::-1])
    for name, layout in layouts.items():
        save(folder, name, board(chance(name), name, layout))
    save(folder, 'screen', screen(screenshot))
