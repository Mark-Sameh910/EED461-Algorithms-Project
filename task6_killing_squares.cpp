#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Returns zero-based toothpick midpoints on a doubled grid.
// Even row / odd column = horizontal. Odd row / even column = vertical.
std::vector<std::pair<int, int>> breakAllSquares(int n) {
    if (n < 0) {
        throw std::invalid_argument("Board size must be nonnegative.");
    }
    if (n > (std::numeric_limits<int>::max() - 1) / 2) {
        throw std::length_error("Board coordinates are too large.");
    }

    using Toothpick = std::pair<int, int>;
    const std::size_t width = 2 * n + 1;
    if (width > std::numeric_limits<std::size_t>::max() / width) {
        throw std::length_error("Board dimensions are too large.");
    }

    std::vector<std::vector<Toothpick>> perimeters;
    std::vector<std::vector<std::size_t>> squaresByToothpick(width * width);

    // Build every perimeter, from unit squares up to the whole board.
    for (int side = 1; side <= n; ++side) {
        for (int row = 0; row <= n - side; ++row) {
            for (int col = 0; col <= n - side; ++col) {
                auto& perimeter = perimeters.emplace_back();
                for (int offset = 0; offset < side; ++offset) {
                    perimeter.emplace_back(2 * row, 2 * (col + offset) + 1);
                    perimeter.emplace_back(2 * (row + side), 2 * (col + offset) + 1);
                    perimeter.emplace_back(2 * (row + offset) + 1, 2 * col);
                    perimeter.emplace_back(2 * (row + offset) + 1, 2 * (col + side));
                }
                for (const auto& [r, c] : perimeter) {
                    squaresByToothpick[static_cast<std::size_t>(r) * width + c]
                        .push_back(perimeters.size() - 1);
                }
            }
        }
    }

    struct Step {
        std::size_t cost = 0;
        std::string previous;
        Toothpick removed;
    };

    // Each character records whether one square is intact. Every move changes
    // at least one '1' to '0', so its successor sorts later in this map.
    const std::string start(perimeters.size(), '1');
    const std::string finish(perimeters.size(), '0');
    std::map<std::string, Step, std::greater<std::string>> dp;
    dp.try_emplace(start);

    for (auto current = dp.begin(); current != dp.end(); ++current) {
        const auto& [state, step] = *current;
        const std::size_t firstIntact = state.find('1');
        if (firstIntact == std::string::npos) {
            break;
        }

        // Every solution must remove an edge of this intact square.
        for (const auto& [r, c] : perimeters[firstIntact]) {
            std::string next = state;
            for (std::size_t square : squaresByToothpick[static_cast<std::size_t>(r) * width + c]) {
                next[square] = '0';
            }

            const std::size_t newCost = step.cost + 1;
            auto [entry, inserted] = dp.try_emplace(next);
            if (inserted || newCost < entry->second.cost) {
                entry->second = {newCost, state, {r, c}};
            }
        }
    }

    // Follow the optimal path backward, then return the moves in forward order.
    std::vector<Toothpick> removed(dp.at(finish).cost);
    std::string state = finish;
    for (std::size_t i = removed.size(); i > 0; --i) {
        const Step& step = dp.at(state);
        removed[i - 1] = step.removed;
        state = step.previous;
    }
    return removed;
}

int main() {
    const std::pair<int, std::size_t> tests[] = {{1, 1}, {2, 3}, {3, 6}, {4, 9}};
    bool passed = true;

    for (const auto& [n, expected] : tests) {
        const auto removed = breakAllSquares(n);
        std::cout << "n = " << n << " | minimum = " << removed.size() << " | removed = [";
        const char* separator = "";
        for (const auto& [row, col] : removed) {
            std::cout << separator << '(' << row << ',' << col << ')';
            separator = ", ";
        }
        std::cout << "]\n";

        if (removed.size() != expected) {
            std::cerr << "Expected " << expected << " removals for n = " << n << '\n';
            passed = false;
        }
    }
    return passed ? 0 : 1;
}
