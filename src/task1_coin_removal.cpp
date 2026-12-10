#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

pair<bool, vector<int>> removeCoins(int n, vector<char> coins) {
    vector<int> flips;
    int leftBound = 0;

    for (int i = 0; i < n; i++) {
        if (coins[i] != 'H') {
            continue;
        }

        if (i + 1 < n) {
            coins[i + 1] = (coins[i + 1] == 'H') ? 'T' : 'H';
        }

        for (int pos = i; pos >= leftBound; pos--) {
            coins[pos] = '.';
            flips.push_back(pos);

            if (pos > leftBound) {
                coins[pos - 1] = 'H';
            }
        }

        leftBound = i + 1;
    }

    if (leftBound == n) {
        return {true, move(flips)};
    }
    return {false, {}};
}

int main() {
    const vector<vector<char>> testCases = {
        {'T', 'H', 'H', 'T', 'H'},
        {'T', 'H', 'H', 'T', 'H', 'H'}
    };

    cout << "Task 1 - Coin Removal\n\n" << boolalpha;
    for (size_t test = 0; test < testCases.size(); test++) {
        const vector<char>& coins = testCases[test];
        const auto [possible, flips] = removeCoins(static_cast<int>(coins.size()), coins);

        cout << "Case " << test + 1 << "\n  Input:";
        for (char coin : coins) {
            cout << ' ' << coin;
        }

        cout << "\n  possible = " << possible << "\n  flips = [";
        for (size_t i = 0; i < flips.size(); i++) {
            cout << (i == 0 ? "" : ", ") << flips[i];
        }
        cout << "]\n\n";
    }
}
