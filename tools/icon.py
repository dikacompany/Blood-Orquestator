"""Draws the icon: a drop of blood made of cells, like the one behind the consoles. Needs Pillow."""
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parent.parent
GROUND, EDGE = (10, 10, 10, 255), (58, 13, 21, 255)
SHADES = [(100, 19, 34), (150, 24, 44), (220, 31, 58), (255, 64, 87)]


def inside(x, y):
    """A drop in a unit square: a circle with a tip above it."""
    cx, cy, r = 0.5, 0.62, 0.28
    if (x - cx) ** 2 + (y - cy) ** 2 <= r * r:
        return True
    if not 0.1 <= y < cy:
        return False
    t = (y - 0.1) / (cy - 0.1)
    return abs(x - cx) <= r * t**0.92


def draw(size):
    scale = 4
    image = Image.new("RGBA", (size * scale,) * 2)
    pen = ImageDraw.Draw(image)
    full = size * scale
    pen.rounded_rectangle((0, 0, full - 1, full - 1), full * 0.2, GROUND, EDGE, max(scale, full // 64))
    cells = 9 if size <= 24 else 13 if size <= 64 else 17
    step = full / cells
    gap = 0 if size <= 24 else step * 0.12
    for row in range(cells):
        for col in range(cells):
            x, y = (col + 0.5) / cells, (row + 0.5) / cells
            if not inside(x, y):
                continue
            lit = 1.75 - ((x - 0.38) ** 2 + (y - 0.52) ** 2) ** 0.5 * 5.2
            shade = SHADES[max(0, min(3, round(lit + 1.4)))]
            left, top = col * step, row * step
            pen.rectangle((left + gap, top + gap, left + step - gap, top + step - gap), shade)
    return image.resize((size, size), Image.LANCZOS)


sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]
images = [draw(size) for size in sizes]
images[-1].save(ROOT / "src/app/assets/icon.ico", append_images=images[:-1], sizes=[(s, s) for s in sizes])
images[-1].save(ROOT / "docs/icon.png")
