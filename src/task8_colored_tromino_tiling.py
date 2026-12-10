def tileTromino(n, missingRow, missingCol):
    """Tile a 2^n x 2^n board (n > 1) minus one missing square with 3-colored right trominoes."""
    size = 2**n
    if n <= 1:
        raise ValueError("n must be > 1.")
    if not (0 <= missingRow < size and 0 <= missingCol < size):
        raise ValueError(f"Missing cell must be between 0 and {size - 1}.")

    tiles = []

    def solve(top, left, curr_size, mr, mc):
        # Base case: 2x2 block -> fill the 3 open cells, color by block parity ('B' or 'G')
        if curr_size == 2:
            cells = [
                (r, c)
                for r in (top, top + 1)
                for c in (left, left + 1)
                if (r, c) != (mr, mc)
            ]
            color = "B" if (top // 2 + left // 2) % 2 == 0 else "G"
            tiles.append((color, cells))
            return

        half = curr_size // 2
        mid_r, mid_c = top + half, left + half

        # Find which quadrant has the missing cell (0=TL, 1=TR, 2=BL, 3=BR)
        quad = (2 if mr >= mid_r else 0) + (1 if mc >= mid_c else 0)

        # Inner corner of each quadrant around the center
        corners = [
            (mid_r - 1, mid_c - 1),  # Top-Left
            (mid_r - 1, mid_c),      # Top-Right
            (mid_r, mid_c - 1),      # Bottom-Left
            (mid_r, mid_c),          # Bottom-Right
        ]

        # Place 1 Yellow ('Y') center tromino covering the other 3 inner corners
        center_cells = [corners[q] for q in range(4) if q != quad]
        tiles.append(("Y", center_cells))

        # Recursively tile all 4 quadrants
        starts = [(top, left), (top, mid_c), (mid_r, left), (mid_r, mid_c)]
        for q in range(4):
            qr, qc = (mr, mc) if q == quad else corners[q]
            solve(starts[q][0], starts[q][1], half, qr, qc)

    solve(0, 0, size, missingRow, missingCol)
    return tiles


def print_board(n, missingRow, missingCol, tiles):
    """Build a 2D list of the board and print it using B, G, Y, and X."""
    size = 2**n
    board = [["." for _ in range(size)] for _ in range(size)]
    board[missingRow][missingCol] = "X"

    for color, cells in tiles:
        for r, c in cells:
            board[r][c] = color

    for row in board:
        print(" ".join(row))


if __name__ == "__main__":
    n = int(input("Enter n (board size 2^n x 2^n, n > 1): "))
    missingRow = int(input(f"Enter missingRow (0 to {2**n - 1}): "))
    missingCol = int(input(f"Enter missingCol (0 to {2**n - 1}): "))

    tiles = tileTromino(n, missingRow, missingCol)

    print(f"\nBoard ({2**n}x{2**n}) | B=Blue, G=Green, Y=Yellow, X=Missing:")
    print_board(n, missingRow, missingCol, tiles)

    print(f"\nTotal trominoes placed: {len(tiles)}")
    for i, (color, cells) in enumerate(tiles, start=1):
        print(f"Tile {i:2d} ({color}): {cells}")