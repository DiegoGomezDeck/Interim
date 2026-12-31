import json
import pathlib
import sys
import tempfile

import bpy

import accessories
import cabinet
import chassis
import diablo
import display
import keyboard
import look
import measures as m
import textures
from dover import dover
from hytype import hytype
from parts import clear, group


def alto_ii(card_layouts):
    alto = group('Xerox Alto II')
    cabinet.cabinet(alto)
    cabinet.platform(alto)
    chassis.chassis(alto, card_layouts)
    diablo.drive(alto)
    display.base(alto, m.BASE_ON_CABINET)
    display.monitor(alto, m.BASE_ON_CABINET, m.MONITOR_TILT)
    keyboard.keyboard(alto, m.KEYBOARD_ON_CABINET)
    accessories.mouse(alto, m.MOUSE_ON_CABINET)
    accessories.keyset(alto, m.KEYSET_ON_CABINET)
    accessories.cable(alto, 'Mouse cable', m.MOUSE_CABLE)
    accessories.cable(alto, 'Keyset cable', m.KEYSET_CABLE)
    accessories.cable(alto, 'Keyboard cable', m.KEYBOARD_CABLE, 3)
    return alto


def build(screenshot, folder):
    card_layouts = json.loads((pathlib.Path(__file__).parent / 'card-layouts.json').read_text())
    bpy.context.preferences.filepaths.save_version = 0
    with tempfile.TemporaryDirectory() as pictures:
        textures.make_all(pictures, screenshot, card_layouts)
        build_both_looks('alto-ii', lambda: alto_ii(card_layouts), pictures, folder)
        build_both_looks('hytype', hytype, pictures, folder)
        build_both_looks('dover', dover, pictures, folder)


def build_both_looks(name, make, pictures, folder):
    clear()
    make()
    look.daylight()
    look.plain()
    save(folder, f'{name}-colors')
    look.textured(pictures)
    save(folder, f'{name}-textures')


def save(folder, name):
    target = pathlib.Path(folder).resolve() / f'{name}.blend'
    bpy.ops.wm.save_as_mainfile(filepath=str(target), compress=True)


if __name__ == '__main__':
    build(*sys.argv[1:3])
