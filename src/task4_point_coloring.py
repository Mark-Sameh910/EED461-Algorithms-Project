from collections import defaultdict, deque
from pathlib import Path


def find_augmenting_path(start, forward, adj, balance, points, colors):
    """BFS for a shortest directed (color-alternating) path to an opposite-sign line."""
    queue = deque([start])
    parent = {start: None}  # node -> (previous_node, edge_index)

    while queue:
        curr = queue.popleft()
        for i in adj[curr]:
            x, y = points[i]
            u, v = ("x", x), ("y", y)

            # Black ('B') is directed u -> v; White ('W') is directed v -> u.
            is_outgoing = (curr == u and colors[i] == "B") or (curr == v and colors[i] == "W")
            if is_outgoing != forward:
                continue

            nxt = v if curr == u else u
            if nxt in parent:
                continue
            parent[nxt] = (curr, i)

            if (forward and balance[nxt] <= -1) or (not forward and balance[nxt] >= 1):
                path = []
                node = nxt
                while parent[node] is not None:
                    prev_node, edge_idx = parent[node]
                    path.append(edge_idx)
                    node = prev_node
                return path

            queue.append(nxt)

    return []


def colorPoints(n, points):
    """
    Colors n distinct points 'B' (Black) or 'W' (White) using Iterative Improvement
    so that on every horizontal and vertical line, |#B - #W| <= 1.
    """
    if n <= 0:
        return []

    adj = defaultdict(list)
    balance = defaultdict(int)  # outdeg - indeg: x has (#B - #W), y has (#W - #B)
    colors = ["B"] * n          # Initial candidate solution: all points Black

    for i, (x, y) in enumerate(points):
        u, v = ("x", x), ("y", y)
        adj[u].append(i)
        adj[v].append(i)
        balance[u] += 1
        balance[v] -= 1

    # Iterative Improvement: flip augmenting paths until every line has |balance| <= 1.
    for line in list(balance):
        while abs(balance[line]) >= 2:
            path = find_augmenting_path(line, balance[line] >= 2, adj, balance, points, colors)
            for i in path:
                x, y = points[i]
                u, v = ("x", x), ("y", y)
                if colors[i] == "B":
                    colors[i] = "W"
                    balance[u] -= 2
                    balance[v] += 2
                else:
                    colors[i] = "B"
                    balance[u] += 2
                    balance[v] -= 2

    return colors


def is_valid_coloring(points, colors):
    """Checks that every vertical and horizontal line satisfies |#B - #W| <= 1."""
    x_counts = defaultdict(lambda: [0, 0])  # [black, white]
    y_counts = defaultdict(lambda: [0, 0])

    for (x, y), c in zip(points, colors):
        idx = 0 if c == "B" else 1
        x_counts[x][idx] += 1
        y_counts[y][idx] += 1

    valid = (
        all(abs(b - w) <= 1 for b, w in x_counts.values())
        and all(abs(b - w) <= 1 for b, w in y_counts.values())
    )
    return valid, dict(sorted(x_counts.items())), dict(sorted(y_counts.items()))


def load_test_cases(filepath):
    """Reads test cases from inputs/task4_test_cases.txt."""
    cases = []
    for raw in Path(filepath).read_text(encoding="utf-8").splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        data, desc = (line.split("#", 1) + [""])[:2]
        _, pts_part = data.split("|", 1)
        pts = [tuple(map(int, p.strip("()").split(","))) for p in pts_part.split()]
        cases.append((desc.strip(), pts))
    return cases


def print_grid(points, colors, x_counts, y_counts, valid):
    """Displays the colored points as an aligned 2D grid with row/column B/W counts."""
    color_at = dict(zip(points, colors))
    xs = list(x_counts.keys())
    ys = list(reversed(y_counts.keys()))
    col_w = 5

    header = "       x: " + "".join(f"{x:^{col_w}}" for x in xs)
    border = "         +" + "-" * (len(xs) * col_w) + "+"
    print(header)
    print(border)
    for y in ys:
        cells = "".join(f"{color_at.get((x, y), '.'):^{col_w}}" for x in xs)
        b, w = y_counts[y]
        print(f"    y={y:>2} |{cells}| {b}B/{w}W")
    print(border)
    col_bw = "".join(f"{f'{x_counts[x][0]}/{x_counts[x][1]}':^{col_w}}" for x in xs)
    print(f"     B/W: {col_bw}  valid = {valid}\n")


if __name__ == "__main__":
    input_file = Path(__file__).resolve().parent.parent / "inputs" / "task4_test_cases.txt"
    cases = load_test_cases(input_file)

    print("Task 4 - Point Coloring (Iterative Improvement)\n")
    for idx, (desc, pts) in enumerate(cases, start=1):
        colors = colorPoints(len(pts), pts)
        valid, x_counts, y_counts = is_valid_coloring(pts, colors)

        print(f"Case {idx}: {desc} (n = {len(pts)})")
        print(f"  colors = {colors}")
        print_grid(pts, colors, x_counts, y_counts, valid)