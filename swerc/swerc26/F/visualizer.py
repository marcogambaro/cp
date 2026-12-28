# +------------------+
# |    SWERC 2026    |
# | Connect the Dots |
# +------------------+
#
# You can use this Python script to help you visualize the output of your solution.
# This tool accepts as input the output of your program.
# It opens a browser tab with the visualization.
#
# Usage:
#     python3 visualizer.py < output.txt
# or
#     ./your_solution < input.txt | python3 visualizer.py


import json
import os
import sys
import tempfile
import webbrowser

MAX_VERTICES = 1000
MAX_CASES_SHOWN = 10


class FormatError(Exception):
    pass


def parse_int(tokens, idx, name):
    if idx >= len(tokens):
        raise FormatError(f"Unexpected end of input while reading {name}.")
    try:
        return int(tokens[idx]), idx + 1
    except ValueError:
        raise FormatError(f"Expected integer for {name}, got '{tokens[idx]}'.")


def parse_output(text):
    tokens = text.split()
    if not tokens:
        raise FormatError("Empty output.")

    cases = []
    idx = 0
    while idx < len(tokens):
        case_num = len(cases) + 1
        verdict = tokens[idx].lower()
        idx += 1

        if verdict == "no":
            cases.append({"verdict": "no"})
            continue
        if verdict != "yes":
            raise FormatError(f"Case {case_num}: expected 'yes' or 'no', got '{tokens[idx - 1]}'.")

        m, idx = parse_int(tokens, idx, f"case {case_num} polyline count m")
        if m < 1:
            raise FormatError(f"Case {case_num}: m must be at least 1, got {m}.")

        polylines = []
        total_vertices = 0

        for p in range(1, m + 1):
            k, idx = parse_int(tokens, idx, f"case {case_num} polyline {p} edge count k")
            if k < 1:
                raise FormatError(f"Case {case_num}, polyline {p}: k must be at least 1, got {k}.")

            total_vertices += k
            if total_vertices > MAX_VERTICES:
                raise FormatError(f"Case {case_num}: exceeds maximum of {MAX_VERTICES} vertices.")

            x1, idx = parse_int(tokens, idx, f"case {case_num} polyline {p} start x")
            y1, idx = parse_int(tokens, idx, f"case {case_num} polyline {p} start y")

            vertices = [(x1, y1)]
            directions = []

            for e in range(1, k + 1):
                if idx >= len(tokens):
                    raise FormatError(f"Case {case_num}, polyline {p}: unexpected end of input at edge {e}.")
                d = tokens[idx]
                idx += 1
                if d not in ("U", "D", "L", "R"):
                    raise FormatError(f"Case {case_num}, polyline {p}, edge {e}: invalid direction '{d}'.")

                nx, idx = parse_int(tokens, idx, f"case {case_num} polyline {p} edge {e} x")
                ny, idx = parse_int(tokens, idx, f"case {case_num} polyline {p} edge {e} y")

                directions.append(d)
                vertices.append((nx, ny))

            polylines.append({"vertices": vertices, "directions": directions})

        cases.append({"verdict": "yes", "polylines": polylines})

    return cases


HTML_TEMPLATE = """<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<title>SWERC 2026 - Connect the Dots</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    font-family: Arial, Helvetica, system-ui, -apple-system, sans-serif;
    background: #f1f5f9;
    color: #1e293b;
    padding: 12px;
  }
  header {
    display: flex;
    flex-wrap: wrap;
    justify-content: space-between;
    align-items: center;
    gap: 12px;
    background: #ffffff;
    border: 1px solid #cbd5e1;
    border-radius: 8px;
    padding: 9px 14px;
    margin-bottom: 12px;
    font-size: 13px;
  }
  .legend { display: flex; flex-wrap: wrap; gap: 16px; align-items: center; }
  .legend-item { display: inline-flex; align-items: center; gap: 6px; }
  .swatch-edge { width: 18px; height: 4px; background: black; border-radius: 2px; display: inline-block; }
  .swatch-vert { width: 10px; height: 10px; border-radius: 50%; background: black; display: inline-block; }
  .grid {
    display: grid;
    grid-template-columns: repeat(2, minmax(0, 1fr));
    gap: 12px;
  }
  .card {
    background: #ffffff;
    border: 1px solid #cbd5e1;
    border-radius: 8px;
    padding: 10px 12px;
    display: flex;
    flex-direction: column;
  }
  .card-title {
    font-size: 13px;
    font-weight: 600;
    margin-bottom: 6px;
    color: #0f172a;
  }
  .no-box {
    flex: 1;
    min-height: 340px;
    border: 1.5px dashed #94a3b8;
    border-radius: 6px;
    background: #f8fafc;
    display: flex;
    align-items: center;
    justify-content: center;
    color: #64748b;
    font-size: 15px;
  }
  svg { width: 100%; height: 340px; display: block; }
</style>
</head>
<body>
<header>
  <strong id="summary"></strong>
  <div class="legend">
    <span class="legend-item"><span class="swatch-vert"></span>Vertex (hover for coordinates)</span>
    <span class="legend-item"><span class="swatch-edge"></span>Edge</span>
    <span class="legend-item">
      <svg style="width:34px;height:12px" viewBox="0 0 34 12">
        <polygon points="10,6 1,1.5 1,10.5" fill="#f97316"/>
        <polygon points="21,6 12,1.5 12,10.5" fill="#a855f7"/>
        <polygon points="32,6 23,1.5 23,10.5" fill="#06b6d4"/>
      </svg>Edge direction
    </span>
  </div>
</header>
<main class="grid" id="grid"></main>

<script>
const PAYLOAD = __DATA__;
const NS = "http://www.w3.org/2000/svg";

const ARROW_PALETTE = [
  "#a855f7", // purple
  "#f97316", // orange
  "#06b6d4", // turquoise
  "#10b981", // emerald
  "#ec4899", // pink
  "#eab308", // yellow
  "#84cc16", // lime
  "#f43f5e", // rose
  "#14b8a6", // teal
  "#8b5cf6"  // violet
];

function el(tag, attrs = {}) {
  const node = document.createElementNS(NS, tag);
  for (const [k, v] of Object.entries(attrs)) node.setAttribute(k, String(v));
  return node;
}

function niceStep(span) {
  if (span <= 32) return 1;
  const raw = Math.max(span / 16, 1);
  const mag = Math.pow(10, Math.floor(Math.log10(raw)));
  for (const m of [1, 2, 5, 10]) {
    const step = Math.round(m * mag);
    if (step >= raw) return Math.max(1, step);
  }
  return Math.max(1, Math.round(mag));
}

function edgeSegments(x1, y1, d, x2, y2, tx0, ty0, tx1, ty1) {
  if (d === "R") return x1 < x2 ? [[x1, y1, x2, y2]] : [[x1, y1, tx1, y1], [tx0, y2, x2, y2]];
  if (d === "L") return x1 > x2 ? [[x1, y1, x2, y2]] : [[x1, y1, tx0, y1], [tx1, y2, x2, y2]];
  if (d === "U") return y1 < y2 ? [[x1, y1, x2, y2]] : [[x1, y1, x1, ty1], [x2, ty0, x2, y2]];
  return y1 > y2 ? [[x1, y1, x2, y2]] : [[x1, y1, x1, ty0], [x2, ty1, x2, y2]];
}

function trianglePoints(cx, cy, d, r = 5.8) {
  if (d === "U") return `${cx},${cy - r} ${cx - r * 0.85},${cy + r * 0.75} ${cx + r * 0.85},${cy + r * 0.75}`;
  if (d === "D") return `${cx},${cy + r} ${cx - r * 0.85},${cy - r * 0.75} ${cx + r * 0.85},${cy - r * 0.75}`;
  if (d === "L") return `${cx - r},${cy} ${cx + r * 0.75},${cy - r * 0.85} ${cx + r * 0.75},${cy + r * 0.85}`;
  return `${cx + r},${cy} ${cx - r * 0.75},${cy - r * 0.85} ${cx - r * 0.75},${cy + r * 0.85}`;
}

function renderCase(c, idx) {
  const card = document.createElement("section");
  card.className = "card";

  const title = document.createElement("div");
  title.className = "card-title";
  card.appendChild(title);

  if (c.verdict === "no") {
    title.textContent = `Case ${idx}: NO`;
    const box = document.createElement("div");
    box.className = "no-box";
    box.textContent = "(No reconstruction)";
    card.appendChild(box);
    return card;
  }

  const allPts = c.polylines.flatMap(p => p.vertices);
  const declaredVerts = c.polylines.reduce((sum, p) => sum + p.directions.length, 0);
  let minX = Infinity, maxX = -Infinity, minY = Infinity, maxY = -Infinity;
  for (const [x, y] of allPts) {
    if (x < minX) minX = x;
    if (x > maxX) maxX = x;
    if (y < minY) minY = y;
    if (y > maxY) maxY = y;
  }

  const tx0 = minX - 2, tx1 = maxX + 2;
  const ty0 = minY - 2, ty1 = maxY + 2;
  title.textContent = `Case ${idx}: YES (${declaredVerts} ${declaredVerts == 1 ? "vertex" : "vertices"}, ${c.polylines.length} ${c.polylines.length == 1 ? "polyline" : "polylines"})`;

  const W = 620, H = 340;
  const padL = 72, padR = 22, padT = 14, padB = 30;
  const availW = W - padL - padR;
  const availH = H - padT - padB;
  const spanX = tx1 - tx0;
  const spanY = ty1 - ty0;
  const scale = Math.min(availW / spanX, availH / spanY);
  const plotW = spanX * scale;
  const plotH = spanY * scale;
  const ox = padL + (availW - plotW) / 2;
  const oy = padT + (availH - plotH) / 2;

  const toX = x => ox + (x - tx0) * scale;
  const toY = y => oy + (ty1 - y) * scale;

  const svg = el("svg", { viewBox: `0 0 ${W} ${H}` });
  const sx0 = toX(tx0), sx1 = toX(tx1);
  const sy0 = toY(ty1), sy1 = toY(ty0);

  // Tile background
  svg.appendChild(el("rect", { x: sx0, y: sy0, width: sx1 - sx0, height: sy1 - sy0, fill: "#f8fafc" }));

  // Cartesian grid lines and tick labels
  const stepX = niceStep(spanX);
  const stepY = niceStep(spanY);
  let lastLabelRight = -Infinity;

  for (let gx = Math.ceil(tx0 / stepX) * stepX; gx <= tx1; gx += stepX) {
    const sx = toX(gx);
    svg.appendChild(el("line", { x1: sx, y1: sy0, x2: sx, y2: sy1, stroke: "#e2e8f0", "stroke-width": 1 }));
    const labelStr = String(gx);
    const estWidth = labelStr.length * 6;
    if (sx - estWidth / 2 > lastLabelRight + 5) {
      const txt = el("text", {
        x: sx, y: sy1 + 15, "text-anchor": "middle",
        "font-size": 9.5, fill: "#475569", "font-family": "monospace"
      });
      txt.textContent = labelStr;
      svg.appendChild(txt);
      lastLabelRight = sx + estWidth / 2;
    }
  }

  let lastLabelY = Infinity;
  for (let gy = Math.ceil(ty0 / stepY) * stepY; gy <= ty1; gy += stepY) {
    const sy = toY(gy);
    svg.appendChild(el("line", { x1: sx0, y1: sy, x2: sx1, y2: sy, stroke: "#e2e8f0", "stroke-width": 1 }));
    if (lastLabelY - sy >= 10) {
      const txt = el("text", {
        x: sx0 - 7, y: sy + 3.2, "text-anchor": "end",
        "font-size": 9.5, fill: "#475569", "font-family": "monospace"
      });
      txt.textContent = String(gy);
      svg.appendChild(txt);
      lastLabelY = sy;
    }
  }

  // Tile border
  svg.appendChild(el("rect", {
    x: sx0, y: sy0, width: sx1 - sx0, height: sy1 - sy0,
    fill: "none", stroke: "#475569", "stroke-width": 3.2
  }));

  // Edges and directional midpoint triangles per polyline
  const edgeLayer = el("g");
  const triLayer = el("g");
  c.polylines.forEach((poly, polyIdx) => {
    const arrowColor = ARROW_PALETTE[polyIdx % ARROW_PALETTE.length];
    const verts = poly.vertices;
    const dirs = poly.directions;
    const k = dirs.length;
    for (let j = 0; j < k; j++) {
      const [ax, ay] = verts[j];
      const [bx, by] = verts[j + 1];
      const d = dirs[j];
      for (const [p1x, p1y, p2x, p2y] of edgeSegments(ax, ay, d, bx, by, tx0, ty0, tx1, ty1)) {
        const u1 = toX(p1x), v1 = toY(p1y);
        const u2 = toX(p2x), v2 = toY(p2y);
        edgeLayer.appendChild(el("line", {
          x1: u1, y1: v1, x2: u2, y2: v2,
          stroke: "black", "stroke-width": 3.2, "stroke-linecap": "round"
        }));
        triLayer.appendChild(el("polygon", {
          points: trianglePoints((u1 + u2) / 2, (v1 + v2) / 2, d, 5.8),
          fill: arrowColor
        }));
      }
    }
  });
  svg.appendChild(edgeLayer);
  svg.appendChild(triLayer);

  // Vertices
  const vertLayer = el("g");
  for (const [vx, vy] of allPts) {
    const circle = el("circle", {
      cx: toX(vx), cy: toY(vy), r: 4.6,
      fill: "black"
    });
    const tip = el("title");
    tip.textContent = `(${vx}, ${vy})`;
    circle.appendChild(tip);
    vertLayer.appendChild(circle);
  }
  svg.appendChild(vertLayer);

  card.appendChild(svg);
  return card;
}

document.getElementById("summary").textContent =
  `SWERC 2026 - Connect the Dots (showing ${PAYLOAD.shown.length} of ${PAYLOAD.total} test cases)`;
const grid = document.getElementById("grid");
PAYLOAD.shown.forEach((c, i) => grid.appendChild(renderCase(c, i + 1)));
</script>
</body>
</html>
"""


def main():
    raw = sys.stdin.read()
    try:
        cases = parse_output(raw)
    except FormatError as exc:
        sys.stderr.write(f"Format error: {exc}\n")
        sys.exit(1)

    payload = json.dumps({
        "total": len(cases),
        "shown": cases[:MAX_CASES_SHOWN],
    }).replace("</", "<\\/")

    html = HTML_TEMPLATE.replace("__DATA__", payload)

    fd, path = tempfile.mkstemp(prefix="swerc_motif_", suffix=".html")
    with os.fdopen(fd, "w", encoding="utf-8") as f:
        f.write(html)

    sys.stderr.write(f"Rendered visualization to {path}\n")
    webbrowser.open(f"file://{os.path.abspath(path)}")


if __name__ == "__main__":
    main()