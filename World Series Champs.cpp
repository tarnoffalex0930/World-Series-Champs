// WorldSeries.cpp

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

bool loadFileLines(const string& path, vector<string>& lines) {
    ifstream fin(path);
    if (!fin.is_open()) {
        cerr << "Error: Unable to open " << path << "\n";
        return false;
    }
    string s;
    while (getline(fin, s)) {
        // trim
        auto start = s.find_first_not_of(" \t\r\n");
        auto end = s.find_last_not_of(" \t\r\n");
        if (start == string::npos) continue;
        string trimmed = s.substr(start, end - start + 1);
        lines.push_back(trimmed);
    }
    fin.close();
    return true;
}

int findTeamIndex(const vector<string>& teams, const string& name) {
    for (size_t i = 0; i < teams.size(); ++i) {
        if (teams[i] == name) return static_cast<int>(i);
    }
    return -1;
}

void countWins(const vector<string>& teams, const vector<string>& winners, vector<int>& counts) {
    counts.assign(teams.size(), 0);
    for (const auto& w : winners) {
        int idx = findTeamIndex(teams, w);
        if (idx >= 0) counts[idx]++;
        // if winner not in teams list, ignore or optionally report (we ignore to be robust)
    }
}

void printAllCounts(const vector<string>& teams, const vector<int>& counts) {
    cout << "World Series Wins by Team\n";
    cout << "-------------------------\n";
    for (size_t i = 0; i < teams.size(); ++i) {
        cout << teams[i] << ": " << counts[i] << "\n";
    }
}

void toLowerInplace(string& s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
}

string getLineTrimLower() {
    string input;
    getline(cin, input);
    auto start = input.find_first_not_of(" \t\r\n");
    if (start == string::npos) return string();
    auto end = input.find_last_not_of(" \t\r\n");
    string trimmed = input.substr(start, end - start + 1);
    return trimmed;
}

int main() {
    cout << "World Series Champions Program\n";
    string teamsFile = "Teams.txt";
    string winnersFile = "WorldSeriesWinners.txt";

    vector<string> teams;
    vector<string> winners;
    if (!loadFileLines(teamsFile, teams)) return 1;
    if (!loadFileLines(winnersFile, winners)) return 1;
    if (teams.empty()) { cerr << "Error: Teams file is empty.\n"; return 1; }
    vector<int> counts;
    countWins(teams, winners, counts);

    printAllCounts(teams, counts);
    cout << "\nEnter team name to query wins (type 'ALL' to list, 'QUIT' to exit):\n";

    while (true) {
        cout << "> ";
        string query = getLineTrimLower();
        if (query.empty()) { cout << "(enter a team name or QUIT)\n"; continue; }
        string qUpper = query;
        // convert to uppercase for quit/all checks
        string qUpperTemp = qUpper;
        transform(qUpperTemp.begin(), qUpperTemp.end(), qUpperTemp.begin(), ::toupper);
        if (qUpperTemp == "QUIT") break;
        if (qUpperTemp == "ALL") {
            printAllCounts(teams, counts);
            continue;
        }

        // find team ignoring case
        int idx = -1;
        for (size_t i = 0; i < teams.size(); ++i) {
            string t = teams[i];
            string tLow = t;
            transform(tLow.begin(), tLow.end(), tLow.begin(), ::tolower);
            if (tLow == query) { idx = static_cast<int>(i); break; }
        }
        if (idx >= 0) {
            cout << teams[idx] << " has won " << counts[idx] << " World Series.\n";
        }
        else {
            cout << "Team not found. Type 'ALL' to see list of valid teams.\n";
        }
    }

    cout << "Goodbye.\n";
    return 0;
}
