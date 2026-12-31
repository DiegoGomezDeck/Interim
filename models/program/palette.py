from dataclasses import dataclass


@dataclass(frozen=True)
class Paint:
    colour: str
    roughness: float = 0.5
    metallic: float = 0
    tile: float = 120
    texture: str = ''
    alpha: float = 1


PAINTS = {
    'cabinet': Paint('#cdc3b4', 0.55, texture='cabinet-paint'),
    'platform': Paint('#d8d3c4', 0.5, texture='cabinet-paint'),
    'cream': Paint('#e6dfca', 0.5, texture='cream-plastic'),
    'keyboard shell': Paint('#e3dbc4', 0.5, texture='cream-plastic'),
    'pedestal': Paint('#dcdad0', 0.4),
    'bezel': Paint('#1d1f26', 0.7, texture='bezel'),
    'black': Paint('#151515', 0.6),
    'rubber': Paint('#1a1a1a', 0.8),
    'void': Paint('#0b0b0b', 0.95),
    'panel black': Paint('#17171a', 0.5),
    'glass': Paint('#1c1f20', 0.06, alpha=0.45),
    'tube': Paint('#6d7672', 0.12),
    'phosphor': Paint('#8d9791', 0.2),
    'aluminium': Paint('#b9b8b4', 0.35, 0.85, texture='brushed-metal'),
    'ear metal': Paint('#8e9093', 0.45, 0.6, texture='brushed-metal'),
    'steel': Paint('#a9aaac', 0.3, 0.95),
    'chrome': Paint('#cfd0d2', 0.12, 1),
    'key light': Paint('#c9c3b9', 0.4),
    'key dark': Paint('#3b3a3f', 0.4),
    'legend dark': Paint('#2a2828', 0.5),
    'legend light': Paint('#e8e6df', 0.5),
    'button white': Paint('#ece9e0', 0.35),
    'button yellow': Paint('#eebf1e', 0.35),
    'button orange': Paint('#ea5a24', 0.35),
    'button red': Paint('#c8242c', 0.35),
    'olive': Paint('#8f8a5c', 0.5),
    'badge': Paint('#2f4a5e', 0.35, 0.3),
    'badge metal': Paint('#c4ccd0', 0.3, 0.8),
    'mouse': Paint('#e6d9b4', 0.4),
    'mouse button': Paint('#4a5057', 0.4),
    'keyset paddle': Paint('#212225', 0.6),
    'zinc': Paint('#b59a55', 0.4, 0.7, texture='zinc-chromate'),
    'power blue': Paint('#3c6f98', 0.5),
    'fan black': Paint('#1b1b1c', 0.5),
    'fan green': Paint('#4d7b5a', 0.5),
    'board green': Paint('#3f6b45', 0.5),
    'board edge': Paint('#7c8a52', 0.5),
    'chip black': Paint('#22211f', 0.4),
    'chip gold': Paint('#c8a24a', 0.35, 0.6),
    'socket green': Paint('#1f6f68', 0.5),
    'socket red': Paint('#8c2f2b', 0.5),
    'gold': Paint('#d4a93c', 0.3, 0.9),
    'ejector': Paint('#e9e6da', 0.5),
    'ribbon': Paint('#a9aaa8', 0.6),
    'wire red': Paint('#b32a2a', 0.5),
    'wire blue': Paint('#2d5fae', 0.5),
    'wire orange': Paint('#d97a24', 0.5),
    'wire yellow': Paint('#dcc23a', 0.5),
    'wire white': Paint('#dddcd6', 0.5),
    'dial': Paint('#5cc9a4', 0.4),
    'anode': Paint('#7a3a26', 0.35),
    'copper': Paint('#a5542f', 0.35, 0.7),
    'platter': Paint('#5b3a2a', 0.18, 0.3),
    'cartridge': Paint('#e9e7e0', 0.4),
    'diablo blue': Paint('#86aecb', 0.45),
    'board clear': Paint('#8a8c80', 0.4),
    'dover light': Paint('#b3b6ba', 0.5, tile=400, texture='dover-light'),
    'dover grey': Paint('#8f9296', 0.5, tile=400, texture='dover-grey'),
    'dover dark': Paint('#66696b', 0.55, tile=400, texture='dover-dark'),
    'dover blue': Paint('#2f62c0', 0.45, tile=400, texture='dover-blue'),
    'lamp green': Paint('#4fae5c', 0.3),
    'paper': Paint('#f1eee6', 0.8),
    'label': Paint('#e7e2d0', 0.6),
    'filter': Paint('#9a9a94', 0.6, 0.5),
}
