# Task 8 — Colored Tromino Tiling

- **Owner:** Beshoy Zaki
- **Required Technique:** Divide and Conquer
- **Function Signature:** `tileTromino(n: int, missingRow: int, missingCol: int) -> list[Tromino]`
- **Implementation:** [`src/task8_colored_tromino_tiling.py`](../src/task8_colored_tromino_tiling.py)
- **Test Inputs:** [`inputs/task8_test_cases.txt`](../inputs/task8_test_cases.txt)

---

## 1. Assumptions

1. **Board Size ($n > 1$):** As specified, the board has dimensions $2^n \times 2^n$ with integer $n > 1$ (so the smallest valid input is $4 \times 4$). Invalid values ($n \le 1$ or non-integer inputs) raise an error.
2. **Zero-Based Coordinates:** `missingRow` and `missingCol` are zero-based integers satisfying $0 \le \text{missingRow}, \text{missingCol} < 2^n$.
3. **Edge Adjacency:** Two distinct right trominoes conflict if and only if they contain cells sharing a horizontal or vertical edge (Manhattan distance $1$). Diagonal corner-to-corner contact does not count as sharing an edge.
4. **Three Colors:** The three available colors are represented as `'B'` (Blue), `'G'` (Green), and `'Y'` (Yellow). Each output tromino entry is a `(color, cells)` tuple giving its color and its three `(row, col)` coordinates.

---

## 2. Algorithm Explanation (Divide and Conquer)

The algorithm solves both **tiling** and **3-coloring** in a single Divide-and-Conquer pass with $O(1)$ work per recursive call:

1. **Base Case ($2 \times 2$ subboard):**
   - Exactly one of the 4 cells is missing (or already covered by a center tromino from an enclosing recursive call).
   - Place one right tromino on the remaining 3 cells.
   - Assign its color using the **checkerboard parity of its $2 \times 2$ block coordinates** $(R, C) = (\text{top} / 2,\ \text{left} / 2)$:
     - `"Blue"` if $(R + C) \bmod 2 = 0$ (even block)
     - `"Green"` if $(R + C) \bmod 2 = 1$ (odd block)

2. **Divide ($2^k \times 2^k$ subboard with $k \ge 2$):**
   - Split the board along its horizontal and vertical midlines into four $2^{k-1} \times 2^{k-1}$ quadrants: Top-Left (TL), Top-Right (TR), Bottom-Left (BL), and Bottom-Right (BR).
   - Identify which quadrant contains the missing square.

3. **Place Center Tromino (Bridge Step):**
   - Place one **center tromino** covering the single inner corner cell of each of the **other three quadrants** around the center of the subboard.
   - Assign every center tromino the third color: **`"Yellow"`**.
   - Now every one of the four $2^{k-1} \times 2^{k-1}$ quadrants has **exactly one** missing/occupied square.

4. **Conquer & Combine:**
   - Recursively tile and color all four $2^{k-1} \times 2^{k-1}$ quadrants.
   - Combine the center tromino with the tiles produced by the four recursive subcalls. No post-processing recoloring or backtracking is required.

### Proof of Correctness (Why 3 Colors Always Suffice Without Conflicts)

Every placed tromino belongs to one of two classes: **base-case tiles** (`Blue`/`Green`, inside a single $2 \times 2$ block) or **center tiles** (`Yellow`, placed at level $k \ge 2$):

1. **Base-case vs. Base-case:** Every base-case tile lies completely inside a single $2 \times 2$ block $(R, C)$. Any two cells in distinct base-case tiles that share an edge must lie in horizontally or vertically adjacent $2 \times 2$ blocks, whose $(R + C)$ parities are strictly opposite—so one is `Blue` and the other is `Green`.
2. **Center vs. Base-case:** Center tiles are always `Yellow`, whereas base-case tiles are `Blue` or `Green`, so they can never conflict.
3. **Center vs. Center (Independent Set Property):**
   - *Same level $k \ge 2$:* Two distinct $2^k \times 2^k$ subboards have centers separated by at least $2^k \ge 4$ along at least one axis, and each center tromino spans only 2 cells around its center, leaving at least $2^k - 2 \ge 2$ cells between them.
   - *Different levels $2 \le k_1 < k_2$:* Every cell $(r_1, c_1)$ of a level-$k_1$ center tile satisfies $r_1, c_1 \bmod 2^{k_1} \in \{2^{k_1-1}-1,\ 2^{k_1-1}\}$. Every cell $(r_2, c_2)$ of a level-$k_2$ center tile satisfies $r_2, c_2 \bmod 2^{k_1} \in \{0,\ 2^{k_1}-1\}$ (since $2^{k_1} \mid 2^{k_2-1}$). Because $k_1 \ge 2$, these two sets are disjoint, so $r_1 \ne r_2$ **and** $c_1 \ne c_2$; they can at most touch diagonally at a corner and **never share an edge**.

Hence, no two edge-adjacent trominoes ever share the same color for any $n > 1$ and any missing square position.

---

## 3. Test Cases & Output Screenshots

All 6 test cases from `inputs/task8_test_cases.txt` (plus an exhaustive verification over all 16 missing squares for $n=2$, all 64 for $n=3$, and stress tests up to $n=6$) pass with zero overlaps and zero color conflicts:

| Case | Input `(n, missingRow, missingCol)` | Board Size | Total Tiles $(4^n-1)/3$ | Color Counts (Blue / Green / Yellow) | Status |
|---|---|---|---|---|---|
| 1 | `(2, 0, 0)` | $4 \times 4$ | 5 | 2 / 2 / 1 | PASS |
| 2 | `(2, 1, 2)` | $4 \times 4$ | 5 | 2 / 2 / 1 | PASS |
| 3 | `(3, 2, 5)` | $8 \times 8$ | 21 | 8 / 8 / 5 | PASS |
| 4 | `(3, 7, 7)` | $8 \times 8$ | 21 | 8 / 8 / 5 | PASS |
| 5 | `(4, 6, 10)` | $16 \times 16$ | 85 | 32 / 32 / 21 | PASS |
| 6 | `(5, 13, 19)` | $32 \times 32$ | 341 | 128 / 128 / 85 | PASS |

- Console test output screenshot: [`docs/task8_test_output.png`](task8_test_output.png)
- Visual 3-colored boards screenshot: [`docs/task8_visual_boards.png`](task8_visual_boards.png)

---

## 4. Time & Space Complexity Analysis

Let $S = 2^n$ be the board side length and $N = S^2 = 4^n$ be the total number of squares on the board.

### Time Complexity
Each recursive call on a subboard of side length $S$ performs $O(1)$ work (locating the missing quadrant, creating one center tromino, and coloring it in constant time) and makes 4 recursive calls of side length $S/2$:

$$T(S) = 4\,T(S/2) + \Theta(1), \qquad T(2) = \Theta(1)$$

By the **Master Theorem** ($a = 4,\ b = 2,\ f(S) = \Theta(1)$):
- $\log_b a = \log_2 4 = 2$, and $f(S) = O(S^{2 - \epsilon})$ for $\epsilon = 2 > 0$ (Case 1).
- Therefore:

$$T(S) = \Theta(S^2) = \Theta(4^n) = \Theta(N)$$

Since any valid algorithm must output all $\frac{4^n - 1}{3} = \Theta(4^n)$ trominoes, this running time is **asymptotically optimal**.

### Space Complexity
- **Auxiliary (Recursion Stack) Space:** The recursion tree halves the side length $S = 2^n$ at each level until $S = 2$, giving maximum call-stack depth $n$. Each frame stores $O(1)$ state, so auxiliary space is **$\Theta(n) = \Theta(\log S) = \Theta(\log N)$**.
- **Output Space:** Storing the returned list of $\frac{4^n - 1}{3}$ `Tromino` objects requires **$\Theta(4^n) = \Theta(N)$** space.
- **Total Space Complexity:** **$\Theta(4^n) = \Theta(N)$** (dominated by the required output; no auxiliary $2^n \times 2^n$ board matrix is allocated during the algorithm).
