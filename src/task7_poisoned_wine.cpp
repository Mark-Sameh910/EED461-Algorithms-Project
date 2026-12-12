#include <iostream>
#include <iomanip>
#include <vector>
#include <map>
#include <string>
using namespace std;

const int BARRELS = 1000;
const int FEAST_DAY = 35;
const int DEATH_DELAY = 30;
const int MAX_DAYS = FEAST_DAY - DEATH_DELAY;
const int SURVIVED = -1;

typedef vector<vector<vector<int>>> Schedule;
typedef map<vector<int>, int> Decoder;

vector<vector<int>> splitIntoGroups(const vector<int>& barrels, int k) {
    int size = (barrels.size() + k - 1) / k;
    vector<vector<int>> groups(k);
    for (int i = 0; i < (int)barrels.size(); i++) {
        groups[i / size].push_back(barrels[i]);
    }
    return groups;
}

bool buildPlan(const vector<int>& barrels, int tester, int testers, int days,
               Schedule& schedule, Decoder& decoder, vector<int> outcome) {
    if (barrels.size() == 0) return true;
    if (barrels.size() == 1) {
        while ((int)outcome.size() < testers) outcome.push_back(SURVIVED);
        decoder[outcome] = barrels[0];
        return true;
    }
    if (tester == testers) return false;

    vector<vector<int>> groups = splitIntoGroups(barrels, days + 1);
    for (int g = 0; g <= days; g++) {
        int result;
        if (g < days) {
            for (int b : groups[g]) schedule[tester][g].push_back(b);
            result = g + DEATH_DELAY;
        } else {
            result = SURVIVED;
        }
        vector<int> nextOutcome = outcome;
        nextOutcome.push_back(result);
        if (!buildPlan(groups[g], tester + 1, testers, days, schedule, decoder, nextOutcome)) {
            return false;
        }
    }
    return true;
}

bool designWineTests(int testers, Schedule& schedule, Decoder& decoder) {
    vector<int> barrels;
    for (int b = 1; b <= BARRELS; b++) barrels.push_back(b);

    for (int days = 1; days <= MAX_DAYS; days++) {
        schedule = Schedule(testers, vector<vector<int>>(days));
        decoder.clear();
        if (buildPlan(barrels, 0, testers, days, schedule, decoder, vector<int>())) {
            return true;
        }
    }
    schedule.clear();
    decoder.clear();
    return false;
}

vector<int> simulate(const Schedule& schedule, int poisoned) {
    vector<int> outcome;
    for (int t = 0; t < (int)schedule.size(); t++) {
        int result = SURVIVED;
        for (int d = 0; d < (int)schedule[t].size(); d++) {
            for (int b : schedule[t][d]) {
                if (b == poisoned) result = d + DEATH_DELAY;
            }
        }
        outcome.push_back(result);
    }
    return outcome;
}

string outcomeText(const vector<int>& outcome) {
    string text = "";
    for (int k = 0; k < (int)outcome.size(); k++) {
        if (k > 0) text += " ";
        if (outcome[k] == SURVIVED) text += "-";
        else text += "d" + to_string(outcome[k]);
    }
    return text;
}

void runTest(int testers) {
    cout << "Test case: testers = " << testers << "\n";
    Schedule schedule;
    Decoder decoder;
    bool possible = designWineTests(testers, schedule, decoder);
    cout << "  possible = " << (possible ? "true" : "false") << "\n";
    if (!possible) {
        int outcomes = 1;
        for (int t = 0; t < testers; t++) outcomes *= (MAX_DAYS + 1);
        cout << "  even with all " << MAX_DAYS << " tasting days, at most "
             << outcomes << " outcomes < 1000 barrels\n\n";
        return;
    }

    int days = schedule[0].size();
    cout << "  tasting days used: day 0 to day " << days - 1
         << " -> all deaths known by day " << days - 1 + DEATH_DELAY << "\n";
    cout << "  schedule (number of barrels each tester tastes per day):\n";
    for (int t = 0; t < testers; t++) {
        cout << "    tester " << setw(2) << t + 1 << " ";
        for (int d = 0; d < days; d++) {
            cout << "  day " << d << ": " << setw(3) << schedule[t][d].size() << " ";
        }
        cout << "\n";
    }
    cout << "  e.g. tester 1 on day 0 tastes barrels [";
    for (int k = 0; k < 8; k++) {
        if (k > 0) cout << ", ";
        cout << schedule[0][0][k];
    }
    cout << "] ...\n";
    cout << "  decoder has " << decoder.size() << " entries (death pattern -> barrel)\n";

    int correct = 0;
    for (int p = 1; p <= BARRELS; p++) {
        vector<int> outcome = simulate(schedule, p);
        if (decoder.count(outcome) == 1 && decoder[outcome] == p) correct++;
    }
    cout << "  all 1000 possible poisoned barrels identified correctly: "
         << (correct == BARRELS ? "true" : "false") << "\n";

    int p;
    while (true) {
        cout << "  Enter the poisoned barrel to try (1 to " << BARRELS << "): ";
        if (!(cin >> p)) {
            if (cin.eof()) { cout << "\n"; return; }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  Please enter a whole number.\n";
            continue;
        }
        if (p >= 1 && p <= BARRELS) break;
        cout << "  The barrel must be between 1 and " << BARRELS << ".\n";
    }
    vector<int> outcome = simulate(schedule, p);
    cout << "  poisoned barrel " << setw(4) << p << " -> deaths: " << outcomeText(outcome)
         << " -> decoded barrel " << decoder[outcome] << "\n\n";
}

int main() {
    int testers;
    while (true) {
        cout << "Enter the number of testers (1 to 30, or 0 to stop): ";
        if (!(cin >> testers)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  Please enter a whole number.\n\n";
            continue;
        }
        if (testers == 0) break;
        if (testers < 1 || testers > 30) {
            cout << "  The number of testers must be between 1 and 30.\n\n";
            continue;
        }
        runTest(testers);
    }
    return 0;
}
