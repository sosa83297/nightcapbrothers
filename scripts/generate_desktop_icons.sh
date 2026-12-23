#!/usr/bin/env bash
# Modified by vii from komaruworld/mocktail. See README "About this fork".
# Modified by NightcapBrothers.
# Copyright 2026 Mocktail Project Authors
# SPDX-License-Identifier: Apache-2.0
#
# Makes every icon size, and the SVG that packages ask for, from one picture.

set -euo pipefail

readonly project_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"

if ! python3 -I -c 'import PIL' >/dev/null 2>&1; then
  printf 'Pillow (python3-pil) is required to regenerate desktop icons\n' >&2
  exit 1
fi

python3 -I - "${project_root}/packaging" <<'PYTHON'
import base64
import io
import pathlib
import sys

from PIL import Image

packaging = pathlib.Path(sys.argv[1])
name = "io.github.CoderDayton.nightcap"
sizes = (16, 22, 24, 32, 36, 48, 64, 72, 96, 128, 192, 256, 512)
picture = Image.open(packaging / "nightcapbrothers.png").convert("RGBA")

for size in sizes:
    target = packaging / f"icons/hicolor/{size}x{size}/apps/{name}.png"
    target.parent.mkdir(parents=True, exist_ok=True)
    picture.resize((size, size), Image.LANCZOS).save(target, optimize=True)

# The picture is painted, not drawn with lines, so the SVG only holds it.
png = io.BytesIO()
picture.resize((512, 512), Image.LANCZOS).save(png, "PNG", optimize=True)
data = base64.b64encode(png.getvalue()).decode()
(packaging / f"{name}.svg").write_text(
    '<svg xmlns="http://www.w3.org/2000/svg" '
    'xmlns:xlink="http://www.w3.org/1999/xlink" '
    'width="512" height="512" viewBox="0 0 512 512">'
    f'<image width="512" height="512" xlink:href="data:image/png;base64,{data}"/>'
    "</svg>\n")
print(f"Generated {len(sizes)} hicolor icons and the SVG")
PYTHON
