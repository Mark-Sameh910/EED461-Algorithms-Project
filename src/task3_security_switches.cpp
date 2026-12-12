#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <string>
#include <iomanip>
using namespace std;

void turnOn(int i, int n, vector<int>& toggles);

void turnOff(int i, int n, vector<int>& toggles) {
    if (i > n) return;
    if (i == n) {
        toggles.push_back(n);
        return;
    }
    turnOff(i + 2, n, toggles);
    toggles.push_back(i);
    turnOn(i + 2, n, toggles);
    turnOff(i + 1, n, toggles);
}

void turnOn(int i, int n, vector<int>& toggles) {
    if (i > n) return;
    if (i == n) {
        toggles.push_back(n);
        return;
    }
    turnOn(i + 1, n, toggles);
    turnOff(i + 2, n, toggles);
    toggles.push_back(i);
    turnOn(i + 2, n, toggles);
}

int turnOffSwitches(int n, vector<int>& toggles) {
    toggles.clear();
    turnOff(1, n, toggles);
    return toggles.size();
}

bool isLegal(const vector<int>& state, int n, int s) {
    if (s == n) return true;
    if (state[s + 1] != 1) return false;
    for (int k = s + 2; k <= n; k++) {
        if (state[k] != 0) return false;
    }
    return true;
}

bool checkSequence(int n, const vector<int>& toggles) {
    vector<int> state(n + 1, 1);
    for (int s : toggles) {
        if (!isLegal(state, n, s)) return false;
        state[s] = 1 - state[s];
    }
    for (int k = 1; k <= n; k++) {
        if (state[k] != 0) return false;
    }
    return true;
}

int bfsMinMoves(int n) {
    vector<int> start(n + 1, 1), goal(n + 1, 0);
    start[0] = 0;
    map<vector<int>, int> dist;
    queue<vector<int>> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        vector<int> cur = q.front();
        q.pop();
        if (cur == goal) return dist[cur];
        for (int s = 1; s <= n; s++) {
            if (isLegal(cur, n, s)) {
                vector<int> next = cur;
                next[s] = 1 - next[s];
                if (dist.count(next) == 0) {
                    dist[next] = dist[cur] + 1;
                    q.push(next);
                }
            }
        }
    }
    return -1;
}

string stateText(const vector<int>& state, int n) {
    string text = "";
    for (int k = 1; k <= n; k++) text += char('0' + state[k]);
    return text;
}

void runTest(int n) {
    bool showStates = (n <= 5);
    cout << "Test case: n = " << n << "\n";
    vector<int> toggles;
    int minMoves = turnOffSwitches(n, toggles);
    cout << "  minMoves = " << minMoves << "\n";

    cout << "  toggles  = [";
    int shown = (toggles.size() <= 30) ? toggles.size() : 15;
    for (int k = 0; k < shown; k++) {
        if (k > 0) cout << ", ";
        cout << toggles[k];
    }
    cout << "]";
    if (shown < (int)toggles.size()) cout << " ... (" << toggles.size() << " moves in total)";
    cout << "\n";

    if (showStates) {
        vector<int> state(n + 1, 1);
        cout << "  start      : " << stateText(state, n) << "\n";
        for (int k = 0; k < (int)toggles.size(); k++) {
            int s = toggles[k];
            state[s] = 1 - state[s];
            cout << "  move " << setw(2) << k + 1 << ": " << setw(2) << s << " -> " << stateText(state, n) << "\n";
        }
    }
    cout << "  all moves legal and all switches off: "
         << (checkSequence(n, toggles) ? "true" : "false") << "\n";
    if (n <= 16) {
        cout << "  BFS shortest number of moves        : " << bfsMinMoves(n) << "\n\n";
    } else {
        cout << "  BFS check skipped (too many states for n > 16)\n\n";
    }
}

int main() {
    int n;
    while (true) {
        cout << "Enter the number of switches n (1 to 20, or 0 to stop): ";
        if (!(cin >> n)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  Please enter a whole number.\n\n";
            continue;
        }
        if (n == 0) break;
        if (n < 1 || n > 20) {
            cout << "  n must be between 1 and 20.\n\n";
            continue;
        }
        runTest(n);
    }
    return 0;
}
