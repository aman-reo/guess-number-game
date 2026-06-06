#include <bits/stdc++.h>
using namespace std;

class Difficulty {
public:
    string name;
    int maxNum;
    int maxGuesses;
    string flavour;
    Difficulty(string n, int m, int g, string f)
        : name(n), maxNum(m), maxGuesses(g), flavour(f) {}
};

struct Record {
    string level;
    int guesses;
    bool won;
};

vector<Difficulty> LEVELS = {
    {"Recruit",   50,  9, "Low-grade device. Calibration test."},
    {"Operative", 100, 7, "Civilian area. Stay composed."},
    {"Critical",  200, 6, "High-value target. Focus."},
    {"Black Site",500, 5, "One wrong move ends it all."},
};
vector<Record> session;

void divider(char ch = '-', int w = 54) {
    for (int i = 0; i < w; i++) cout << ch;
    cout << "\n";
}

void boxLine(const string &text, int w = 52) {
    cout << "| " << left << setw(w) << text << " |\n";
}

void banner() {
    divider('=', 54);
    boxLine("  [BOMB DEFUSAL UNIT] — deactivation terminal", 52);
    divider('=', 54);
    boxLine("  \"I hold the code. Find it before time runs out.\"", 52);
    divider('-', 54);
    cout << "\n";
}

string signalRead(int diff, int range) {
    double pct = (double)diff / range;
    if (pct <= 0.02) return "[CRITICAL]  Wire signature locked — nearly there!";
    if (pct <= 0.05) return "[VERY HOT]  Signal is extremely close.";
    if (pct <= 0.10) return "[HOT]       Closing in on the frequency.";
    if (pct <= 0.20) return "[WARM]      Signal is approaching.";
    if (pct <= 0.35) return "[COOL]      Frequency is some distance away.";
    if (pct <= 0.50) return "[COLD]      Signal is far off.";
    return "[STATIC]    No signal detected.";
}

string wireBar(int remaining, int total) {
    string bar = "[";
    for (int i = 0; i < total; i++)
        bar += (i < remaining ? "#" : ".");
    bar += "]";
    return bar;
}

void showScoreboard() {
    if (session.empty()) {
        cout << "No missions logged yet.\n";
        return;
    }
    divider('=', 54);
    cout << "| " << left << setw(13) << "Threat Level"
         << "| " << setw(10) << "Outcome"
         << "| " << setw(9)  << "Attempts"
         << "|\n";
    divider('-', 54);
    for (auto &r : session) {
        cout << "| " << left << setw(13) << r.level
             << "| " << setw(10) << (r.won ? "DEFUSED" : "DETONATED")
             << "| " << setw(9)  << r.guesses
             << "|\n";
    }
    divider('=', 54);
}

void playRound(Difficulty &d) {
    int secret       = rand() % d.maxNum + 1;
    int guessesLeft  = d.maxGuesses;
    int totalGuesses = 0;
    bool won         = false;
    vector<int> history;

    cout << "\n";
    divider('=', 54);
    cout << "  THREAT LEVEL : " << d.name << "\n";
    cout << "  " << d.flavour << "\n";
    divider('-', 54);
    cout << "  Code range   : 1 – " << d.maxNum << "\n";
    cout << "  Attempts     : " << d.maxGuesses << "\n";
    divider('=', 54);

    while (guessesLeft > 0) {
        if (!history.empty()) {
            cout << "\n  Tried codes : ";
            for (int x : history) cout << x << " ";
            cout << "\n";
        }

        cout << "\n  Wires left : "
             << wireBar(guessesLeft, d.maxGuesses)
             << " " << guessesLeft << "\n";
        cout << "  Enter code : ";

        string line;
        getline(cin, line);

        bool valid = !line.empty();
        for (char c : line) {
            if (!isdigit(c)) { valid = false; break; }
        }
        if (!valid) { cout << "  Invalid input. Enter digits only.\n"; continue; }

        int guess = stoi(line);
        if (guess < 1 || guess > d.maxNum) {
            cout << "  Code must be between 1 and " << d.maxNum << ".\n";
            continue;
        }

        history.push_back(guess);
        totalGuesses++;
        guessesLeft--;

        if (guess == secret) {
            won = true;
            cout << "\n";
            divider('=', 54);
            cout << "  *** DEVICE DEACTIVATED ***\n";
            cout << "  Correct code  : " << secret << "\n";
            cout << "  Attempts used : " << totalGuesses << "\n";
            divider('=', 54);
            break;
        }

        cout << "\n  --> " << (guess < secret ? "Go HIGHER" : "Go LOWER") << "\n";
        cout << "  --> " << signalRead(abs(secret - guess), d.maxNum) << "\n";
    }

    if (!won) {
        cout << "\n";
        divider('=', 54);
        cout << "  *** DETONATION ***\n";
        cout << "  All attempts exhausted.\n";
        cout << "  The code was : " << secret << "\n";
        divider('=', 54);
    }

    divider('-', 54);
    cout << "  MISSION SUMMARY\n";
    cout << "  Threat Level : " << d.name << "\n";
    cout << "  Outcome      : " << (won ? "DEFUSED" : "DETONATED") << "\n";
    cout << "  Attempts     : " << totalGuesses << "\n";
    divider('-', 54);

    session.push_back({d.name, totalGuesses, won});
}

int chooseDifficulty() {
    divider('-', 54);
    cout << "  Select threat level:\n\n";
    for (int i = 0; i < (int)LEVELS.size(); i++) {
        cout << "  [" << (i + 1) << "] "
             << left << setw(12) << LEVELS[i].name
             << "  Range: 1-" << LEVELS[i].maxNum
             << "  Attempts: " << LEVELS[i].maxGuesses << "\n";
    }
    divider('-', 54);
    while (true) {
        cout << "  Choice (1-" << LEVELS.size() << "): ";
        string in;
        getline(cin, in);
        bool valid = !in.empty();
        for (char c : in) { if (!isdigit(c)) { valid = false; break; } }
        if (valid) {
            int ch = stoi(in);
            if (ch >= 1 && ch <= (int)LEVELS.size()) return ch - 1;
        }
        cout << "  Invalid. Try again.\n";
    }
}

int main() {
    srand(time(0));
    banner();

    while (true) {
        cout << "\n  [P] New Mission   [S] Debrief   [Q] Abort\n  > ";
        string cmd;
        if (!getline(cin, cmd) || cmd.empty()) continue;

        char ch = tolower(cmd[0]);
        if (ch == 'q') {
            cout << "\n--- Final Debrief ---\n";
            showScoreboard();
            cout << "\nTerminal offline.\n";
            break;
        } else if (ch == 's') {
            showScoreboard();
        } else if (ch == 'p') {
            int idx = chooseDifficulty();
            playRound(LEVELS[idx]);
        } else {
            cout << "  Unknown command. Use P, S, or Q.\n";
        }
    }
    return 0;
}
