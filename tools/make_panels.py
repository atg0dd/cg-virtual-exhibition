"""Draws the wall pictures: timeline.png (2400x600), title.png (2000x300) and the
pedestal nameplates label_*.png (780x210).

Usage (needs Pillow, macOS fonts):  python3 tools/make_panels.py assets/textures
"""
import sys
from PIL import Image, ImageDraw, ImageFont

OUT = sys.argv[1]
FONT = '/System/Library/Fonts/Avenir Next.ttc'
BOLD, DEMI, MEDIUM, REGULAR = 0, 2, 5, 7

def font(size, face):
    return ImageFont.truetype(FONT, size, index=face)

S = 2  # draw at 2x, then shrink: smooth edges

# ---------------------------------------------------------------- timeline
W, H = 2400 * S, 600 * S
paper = (230, 223, 210)
ink = (22, 21, 20)
grey = (62, 58, 54)
gold = (156, 104, 22)

img = Image.new('RGB', (W, H), paper)
d = ImageDraw.Draw(img)
d.rectangle([14 * S, 14 * S, W - 14 * S, H - 14 * S], outline=(200, 192, 178), width=3 * S)

d.text((70 * S, 46 * S), 'A Short History of Computer Graphics', font=font(52 * S, DEMI), fill=ink)
legend_y = 66 * S
lx = W - 470 * S
d.ellipse([lx, legend_y, lx + 26 * S, legend_y + 26 * S], fill=gold)
d.text((lx + 40 * S, legend_y - 8 * S), 'on display in this room', font=font(30 * S, MEDIUM), fill=grey)

# year, title, detail, in this room?
events = [
    (1963, 'Sketchpad', 'Ivan Sutherland', False),
    (1974, 'Z-buffer & texture maps', 'Ed Catmull', False),
    (1975, 'Phong shading', 'Bui Tuong Phong', False),
    (1975, 'Utah Teapot', 'Martin Newell', True),
    (1980, 'Recursive ray tracing', 'Turner Whitted', False),
    (1986, 'Pixar founded', 'Catmull, Smith, Jobs', False),
    (1992, 'OpenGL 1.0', 'Silicon Graphics', False),
    (1994, 'Stanford Bunny', 'Turk & Levoy', True),
    (1995, 'Toy Story', 'first fully CG feature film', False),
    (1996, 'Stanford Dragon', 'Curless & Levoy', True),
    (2002, 'Blender Suzanne', 'Willem-Paul van Overbruggen', True),
    (2012, 'Spot the Cow', 'Keenan Crane', True),
]

line_y = 350 * S
left, right = 130 * S, W - 130 * S
d.line([left - 40 * S, line_y, right + 40 * S, line_y], fill=ink, width=5 * S)
d.polygon([(right + 70 * S, line_y), (right + 40 * S, line_y - 14 * S), (right + 40 * S, line_y + 14 * S)], fill=ink)

step = (right - left) / (len(events) - 1)
f_year, f_title, f_detail = font(44 * S, BOLD), font(30 * S, DEMI), font(24 * S, REGULAR)
for i, (year, title, detail, here) in enumerate(events):
    x = left + i * step
    above = i % 2 == 0
    r = (17 if here else 12) * S
    d.ellipse([x - r, line_y - r, x + r, line_y + r], fill=gold if here else ink)
    tick = 52 * S
    y0, y1 = (line_y - r - tick, line_y - r) if above else (line_y + r, line_y + r + tick)
    d.line([x, y0, x, y1], fill=grey, width=2 * S)
    if above:
        ty = line_y - r - tick - 6 * S
        d.text((x, ty), detail, font=f_detail, fill=grey, anchor='md')
        d.text((x, ty - 34 * S), title, font=f_title, fill=gold if here else ink, anchor='md')
        d.text((x, ty - 74 * S), str(year), font=f_year, fill=ink, anchor='md')
    else:
        ty = line_y + r + tick + 6 * S
        d.text((x, ty), str(year), font=f_year, fill=ink, anchor='ma')
        d.text((x, ty + 56 * S), title, font=f_title, fill=gold if here else ink, anchor='ma')
        d.text((x, ty + 94 * S), detail, font=f_detail, fill=grey, anchor='ma')

img.resize((W // S, H // S), Image.LANCZOS).save(f'{OUT}/timeline.png', optimize=True)

# ---------------------------------------------------------------- title sign
W, H = 2000 * S, 300 * S
board = (30, 31, 36)
img = Image.new('RGB', (W, H), board)
d = ImageDraw.Draw(img)
d.rectangle([10 * S, 10 * S, W - 10 * S, H - 10 * S], outline=gold, width=3 * S)
d.text((W // 2, 128 * S), 'Museum of Computer Graphics History', font=font(92 * S, DEMI), fill=(242, 236, 224), anchor='mm')
d.line([W // 2 - 260 * S, 196 * S, W // 2 + 260 * S, 196 * S], fill=gold, width=3 * S)
d.text((W // 2, 238 * S), 'FROM SKETCHPAD TO SPOT THE COW', font=font(34 * S, MEDIUM), fill=(196, 170, 120), anchor='mm')
img.resize((W // S, H // S), Image.LANCZOS).save(f'{OUT}/title.png', optimize=True)

# ---------------------------------------------------------------- nameplates
# One per exhibit, for the 0.52 x 0.14 m plaque on its pedestal (same 26 : 7 shape)
labels = [
    ('teapot', 'Utah Teapot', '1975  ·  Martin Newell'),
    ('bunny', 'Stanford Bunny', '1994  ·  Greg Turk & Marc Levoy'),
    ('dragon', 'Stanford Dragon', '1996  ·  Stanford Graphics Lab'),
    ('suzanne', 'Blender Suzanne', '2002  ·  Willem-Paul van Overbruggen'),
    ('spot', 'Spot the Cow', '2012  ·  Keenan Crane'),
]
W, H = 780 * S, 210 * S
for key, title, line in labels:
    img = Image.new('RGB', (W, H), (16, 16, 18))
    d = ImageDraw.Draw(img)
    d.rectangle([8 * S, 8 * S, W - 8 * S, H - 8 * S], outline=(150, 112, 50), width=2 * S)
    d.text((W // 2, 88 * S), title, font=font(66 * S, DEMI), fill=(242, 236, 224), anchor='mm')
    d.text((W // 2, 152 * S), line, font=font(34 * S, MEDIUM), fill=(206, 172, 112), anchor='mm')
    img.resize((W // S, H // S), Image.LANCZOS).save(f'{OUT}/label_{key}.png', optimize=True)
