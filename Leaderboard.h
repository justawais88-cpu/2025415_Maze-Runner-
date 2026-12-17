#pragma once

//  Leaderboard.h  -  file handling + arrays + sorting + searching + hash map + BST
//  File handling : scores are appended to time_scores_1_<difficulty>.txt and
//                    read back (parsed) when the leaderboard is opened.
//  Arrays        : all scores live in a dynamic array of ScoreEntry.
//  Sorting       : Bubble / Insertion / Merge sort (+ BST in-order) by time.
//  Searching     : linear search by name, recursive binary search by time.
//  Hash map      : player name -> statistics (games, best, average).
//  BST           : used to compute the rank of a finished run.

#include <fstream>
#include <sstream>
#include <string>
#include "UI.h"
#include "Sorting.h"
#include "HashMap.h"
#include "Tree.h"
using namespace std;

const string DIFF_NAMES[3] = { "Easy", "Medium", "Hard" };

inline string scoreFileName(int diffId) {            // diffId: 1..3 (same naming as before)
    return "time_scores_1_" + to_string(diffId) + ".txt";
}

inline string fmtTime(double t) {
    ostringstream os;
    os.setf(ios::fixed);
    os.precision(2);
    os << t << " s";
    return os.str();
}

struct PlayerStats {
    string displayName;
    int games;
    double bestTime;
    string bestDifficulty;
    double totalTime;
    PlayerStats() : displayName(""), games(0), bestTime(0), bestDifficulty(""), totalTime(0) {}
};

class Leaderboard {
private:
    ScoreEntry* items;          // dynamic array
    int count;
    int capacity;
    HashMap<PlayerStats> players;
    Leaderboard(const Leaderboard&);
    Leaderboard& operator=(const Leaderboard&);

    void grow() {
        capacity *= 2;
        ScoreEntry* bigger = new ScoreEntry[capacity];
        for (int i = 0; i < count; ++i) bigger[i] = items[i];
        delete[] items;
        items = bigger;
    }

    void updateStats(const ScoreEntry& e) {
        string key = lowerCase(e.name);
        PlayerStats* ps = players.get(key);
        if (ps == nullptr) {
            PlayerStats fresh;
            fresh.displayName = e.name;
            fresh.games = 1;
            fresh.bestTime = e.time;
            fresh.bestDifficulty = e.difficulty;
            fresh.totalTime = e.time;
            players.put(key, fresh);
        }
        else {
            ps->games++;
            ps->totalTime += e.time;
            if (e.time < ps->bestTime) { ps->bestTime = e.time; ps->bestDifficulty = e.difficulty; }
        }
    }

public:
    Leaderboard() : items(nullptr), count(0), capacity(16) { items = new ScoreEntry[capacity]; }
    ~Leaderboard() { delete[] items; }

    int size() const { return count; }
    const ScoreEntry& at(int i) const { return items[i]; }

    void add(const ScoreEntry& e) {
        if (count == capacity) grow();
        items[count++] = e;
        updateStats(e);
    }

    // Reads every score file.  Format of one record:
    //   Player Name: <name>
    //   Time: <seconds> seconds
    //   Difficulty: <Easy|Medium|Hard>
    void load() {
        for (int d = 1; d <= 3; ++d) {
            ifstream file(scoreFileName(d).c_str());
            if (!file.is_open()) continue;              // no scores for this level yet
            string line, name, diff;
            double t = -1;
            while (getline(file, line)) {
                if (line.compare(0, 13, "Player Name: ") == 0) name = ui::trim(line.substr(13));
                else if (line.compare(0, 6, "Time: ") == 0) {
                    try { t = stod(line.substr(6)); } catch (...) { t = -1; }
                }
                else if (line.compare(0, 12, "Difficulty: ") == 0) diff = ui::trim(line.substr(12));
                else if (line.compare(0, 3, "---") == 0) {
                    if (!name.empty() && t >= 0) add(ScoreEntry(name, t, diff.empty() ? DIFF_NAMES[d - 1] : diff));
                    name = ""; diff = ""; t = -1;
                }
            }
            file.close();
        }
    }

    static bool saveEntry(const ScoreEntry& e, int diffId) {
        ofstream file(scoreFileName(diffId).c_str(), ios::app);
        if (!file.is_open()) return false;
        file << "Player Name: " << e.name << endl;
        file << "Time: " << e.time << " seconds" << endl;
        file << "Difficulty: " << e.difficulty << endl;
        file << "---------------------" << endl << endl;
        return true;
    }

    PlayerStats* findPlayer(const string& name) { return players.get(lowerCase(name)); }
    int playerCount() const { return players.size(); }

    // copies the entries of one difficulty ("All" = every entry) into a new array
    ScoreEntry* filtered(const string& difficulty, int& outCount) const {
        ScoreEntry* arr = new ScoreEntry[count > 0 ? count : 1];
        outCount = 0;
        for (int i = 0; i < count; ++i)
            if (difficulty == "All" || items[i].difficulty == difficulty) arr[outCount++] = items[i];
        return arr;
    }

    // Rank of a time among the scores of its difficulty, computed with the BST.
    int rankOf(const ScoreEntry& e, int& totalInDifficulty) const {
        ScoreTree tree;
        for (int i = 0; i < count; ++i)
            if (items[i].difficulty == e.difficulty) tree.insert(items[i]);
        totalInDifficulty = tree.size();
        return tree.rankOf(e.time);
    }
};

//  Leaderboard screen
inline void showLeaderboard() {
    Leaderboard lb;
    lb.load();

    const string filters[4] = { "Easy", "Medium", "Hard", "All" };
    const string algos[4] = { "Bubble", "Insertion", "Merge", "BST" };
    const string algoInfo[4] = {
        "Bubble Sort    best O(n)   average/worst O(n^2)   space O(1)",
        "Insertion Sort best O(n)   average/worst O(n^2)   space O(1)",
        "Merge Sort (recursive)   always O(n log n)   space O(n)",
        "BST insert + recursive in-order walk   average O(n log n)   worst O(n^2)" };
    int filter = 0, algo = 2;
    string msg1, msg2;

    while (true) {
        ui::clearScreen();
        ui::banner();
        ui::center(5, "L E A D E R B O A R D", C_LGREEN);

        // tabs
        ui::print(8, 7, "Difficulty :", C_GRAY);
        ui::print(8, 8, "Sort by    :", C_GRAY);
        for (int i = 0; i < 4; ++i) {
            ui::print(22 + i * 14, 7, ui::pad(" " + filters[i], 12), i == filter ? 0x2F : C_WHITE);
            ui::print(22 + i * 14, 8, ui::pad(" " + to_string(i + 1) + " " + algos[i], 12), i == algo ? 0x2F : C_WHITE);
        }

        // build + sort the working array 
        int m = 0;
        ScoreEntry* work = lb.filtered(filters[filter], m);
        SortStats st;
        int treeHeight = 0;
        if (algo == 0) bubbleSort(work, m, st);
        else if (algo == 1) insertionSort(work, m, st);
        else if (algo == 2) mergeSort(work, m, st);
        else {
            ScoreTree tree;
            Stopwatch sw;
            for (int i = 0; i < m; ++i) tree.insert(work[i]);
            tree.toSortedArray(work);
            st.micros = sw.micros();
            treeHeight = tree.height();
        }

        // table
        ui::print(8, 10, ui::pad("Rank", 7) + ui::pad("Player", 20) + ui::pad("Time", 14) + "Difficulty", C_LYELLOW);
        ui::print(8, 11, ui::repeat(LINE_H, 56), C_GRAY);
        if (m == 0) {
            ui::print(8, 13, "No scores yet - play a game in Manual Mode first!", C_GRAY);
        }
        for (int i = 0; i < m && i < 10; ++i) {
            int colour = (i == 0) ? C_LYELLOW : (i < 3 ? C_LCYAN : C_WHITE);
            ui::print(8, 12 + i, ui::pad("#" + to_string(i + 1), 7) + ui::pad(work[i].name, 20) +
                ui::pad(fmtTime(work[i].time), 14) + work[i].difficulty, colour);
        }
        if (m > 10) ui::print(8, 22, "... and " + to_string(m - 10) + " more", C_GRAY);

        // complexity / stats 
        ui::print(8, 25, algoInfo[algo], C_LCYAN);
        string stats = "n = " + to_string(m);
        if (algo < 3) stats += "   comparisons = " + to_string(st.comparisons) + "   moves = " + to_string(st.moves);
        else stats += "   tree height = " + to_string(treeHeight);
        stats += "   time = " + to_string((long long)st.micros) + " us";
        ui::print(8, 26, stats, C_GRAY);

        ui::print(8, 28, "Players in hash map: " + to_string(lb.playerCount()) + "   total scores: " + to_string(lb.size()), C_GRAY);
        if (!msg1.empty()) ui::print(8, 30, msg1, C_LGREEN);
        if (!msg2.empty()) ui::print(8, 31, msg2, C_LGREEN);
        ui::footer("Left/Right: difficulty    1-4: sort method    S: search player    T: rank a time    Esc: back");

        int k = ui::readKey();
        msg1 = msg2 = "";
        if (k == K_ESC) { delete[] work; return; }
        else if (k == K_LEFT)  filter = (filter + 3) % 4;
        else if (k == K_RIGHT) filter = (filter + 1) % 4;
        else if (k >= '1' && k <= '4') algo = k - '1';
        else if (k == 's' || k == 'S') {
            ui::print(8, 34, "Player name: ", C_WHITE);
            string name = ui::trim(ui::readLine(21, 34, C_BWHITE));
            if (!name.empty()) {
                PlayerStats* ps = lb.findPlayer(name);                 // hash map: O(1) average
                long long cmp = 0;
                int idx = linearSearchByName(work, m, name, cmp);     // linear search: O(n)
                if (ps == nullptr) msg1 = "No player called '" + name + "' found.";
                else {
                    msg1 = ps->displayName + ": " + to_string(ps->games) + " game(s), best " + fmtTime(ps->bestTime) +
                        " (" + ps->bestDifficulty + "), average " + fmtTime(ps->totalTime / ps->games);
                    msg2 = "Hash map lookup: 1 bucket probed.  ";
                    if (idx >= 0) msg2 += "Best rank in this list: #" + to_string(idx + 1) + " (linear search used " + to_string(cmp) + " comparisons).";
                    else msg2 += "Not in the currently shown difficulty (linear search checked " + to_string(cmp) + " entries).";
                }
            }
        }
        else if (k == 't' || k == 'T') {
            ui::print(8, 34, "Your time in seconds: ", C_WHITE);
            string s = ui::trim(ui::readLine(30, 34, C_BWHITE));
            try {
                double t = stod(s);
                long long cmp = 0;
                int pos = lowerBoundRec(work, 0, m, t, cmp);           // recursive binary search
                msg1 = "A time of " + fmtTime(t) + " would rank #" + to_string(pos + 1) + " out of " + to_string(m + 1) + " in this list.";
                msg2 = "Binary search needed only " + to_string(cmp) + " comparison(s) - O(log n).";
            }
            catch (...) { msg1 = "Please enter a number, e.g. 25.5"; }
        }
        delete[] work;
    }
}
