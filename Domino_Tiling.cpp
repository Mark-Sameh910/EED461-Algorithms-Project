#include <iostream>
#include <vector>
#include <utility>

using namespace std;

using Cell = pair<int, int>;
using Domino = pair<Cell, Cell>;

bool backtrack(int n, vector<vector<bool>>& visited, vector<Domino>& dominoes) {
    // 1. Find the first uncovered cell
    int target_r = -1, target_c = -1;
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if (!visited[r][c]) {
                target_r = r;
                target_c = c;
                break;
            }
        }
        if (target_r != -1) {
            break;
        }
    }

    // Base case: all squares are covered
    if (target_r == -1) {
        return true;
    }

    // 2. Try placing a horizontal domino: (target_r, target_c) and (target_r, target_c + 1)
    if (target_c + 1 < n && !visited[target_r][target_c + 1]) {
        visited[target_r][target_c] = true;
        visited[target_r][target_c + 1] = true;
        dominoes.push_back({{target_r, target_c}, {target_r, target_c + 1}});

        if (backtrack(n, visited, dominoes)) {
            return true;
        }

        // Backtrack
        dominoes.pop_back();
        visited[target_r][target_c] = false;
        visited[target_r][target_c + 1] = false;
    }

    // 3. Try placing a vertical domino: (target_r, target_c) and (target_r + 1, target_c)
    if (target_r + 1 < n && !visited[target_r + 1][target_c]) {
        visited[target_r][target_c] = true;
        visited[target_r + 1][target_c] = true;
        dominoes.push_back({{target_r, target_c}, {target_r + 1, target_c}});

        if (backtrack(n, visited, dominoes)) {
            return true;
        }

        // Backtrack
        dominoes.pop_back();
        visited[target_r][target_c] = false;
        visited[target_r + 1][target_c] = false;
    }

    return false;
}

pair<bool, vector<Domino>> tileDominoes(int n, Cell missing1, Cell missing2) {
    // Validate board size constraint (2 <= n <= 8)
    if (n < 2 || n > 8) {
        return {false, {}};
    }

    int r1 = missing1.first, c1 = missing1.second;
    int r2 = missing2.first, c2 = missing2.second;

    // Validate bounds, distinctness, and opposite colors
    if (r1 < 0 || r1 >= n || c1 < 0 || c1 >= n ||
        r2 < 0 || r2 >= n || c2 < 0 || c2 >= n ||
        missing1 == missing2 || (r1 + c1) % 2 == (r2 + c2) % 2) {
        return {false, {}};
    }

    // Odd n leaves (n^2 - 2) odd remaining squares, which cannot be covered by 2x1 dominoes
    if ((n * n - 2) % 2 != 0) {
        return {false, {}};
    }

    // Initialize board: true means blocked/covered, false means empty
    vector<vector<bool>> visited(n, vector<bool>(n, false));
    visited[r1][c1] = true;
    visited[r2][c2] = true;

    vector<Domino> dominoes;
    bool possible = backtrack(n, visited, dominoes);

    if (possible) {
        return {true, dominoes};
    }
    return {false, {}};
}

void runTestCase(int testNum, int n, Cell m1, Cell m2) {
    cout << "=== Test Case " << testNum << " (n=" << n 
         << ", missing=(" << m1.first << "," << m1.second << ") & (" 
         << m2.first << "," << m2.second << ")) ===\n";

    pair<bool, vector<Domino>> result = tileDominoes(n, m1, m2);
    bool possible = result.first;
    vector<Domino> dominoes = result.second;

    if (!possible) {
        cout << "Possible: false\n\n";
        return;
    }

    cout << "Possible: true (Total dominoes: " << dominoes.size() << ")\n";

    // Visual ASCII grid for report screenshots
    vector<vector<char>> grid(n, vector<char>(n, '.'));
    grid[m1.first][m1.second] = 'X';
    grid[m2.first][m2.second] = 'X';

    for (const auto& d : dominoes) {
        if (d.first.first == d.second.first) { // Horizontal
            grid[d.first.first][d.first.second] = '<';
            grid[d.second.first][d.second.second] = '>';
        } else { // Vertical
            grid[d.first.first][d.first.second] = '^';
            grid[d.second.first][d.second.second] = 'v';
        }
    }

    cout << "Board Visualization (X = missing, <> = horizontal, ^v = vertical):\n";
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            cout << grid[r][c] << ' ';
        }
        cout << '\n';
    }
    cout << '\n';
}

int main() {
    runTestCase(1, 2, {0, 0}, {0, 1}); // Smallest valid board (1 domino)
    runTestCase(2, 4, {1, 0}, {3, 1}); // Medium board (triggers backtracking)
    runTestCase(3, 8, {0, 0}, {7, 6}); // Maximum valid board (opposite colors, 31 dominoes)
    runTestCase(4, 5, {0, 0}, {0, 1}); // Invalid: odd n (23 remaining squares)
    runTestCase(5, 8, {0, 0}, {7, 7}); // Invalid: opposite corners have the same color

    return 0;
}