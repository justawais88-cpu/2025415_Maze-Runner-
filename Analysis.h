#pragma once

//  Analysis.h  -  TIME COMPLEXITY ANALYSIS
//  Runs the project's own algorithms on growing inputs and shows the measured
//  comparisons / time next to the theoretical Big-O.

#include <cstdlib>
#include <string>
#include "UI.h"
#include "Sorting.h"
#include "HashMap.h"
#include "Maze.h"
using namespace std;

inline string cell(const string& s, int w) { return ui::pad(s, w); }

inline string usOrMs(double us) {
    if (us >= 1000) return to_string((long long)(us / 1000)) + " ms";
    return to_string((long long)us) + " us";
}

// page 1: sorting 
inline void analysisSorting() {
    ui::clearScreen();
    ui::banner();
    ui::center(5, "1/4   SORTING ALGORITHMS  (random integer arrays)", C_LGREEN);
    const int sizes[3] = { 100, 1000, 5000 };
    const string names[3] = { "Bubble Sort", "Insertion Sort", "Merge Sort" };
    const string bigO[3] = { "O(n^2)", "O(n^2)", "O(n log n)" };

    int x = 6, y = 8;
    ui::print(x, y, cell("Algorithm", 18) + cell("Average", 12) + cell("n = 100", 22) + cell("n = 1000", 22) + "n = 5000", C_LYELLOW);
    ui::print(x, y + 1, ui::repeat(LINE_H, 98), C_GRAY);
    ui::print(x, y + 2, cell("", 30) + "(comparisons, time)", C_GRAY);

    srand((unsigned)time(nullptr));
    for (int a = 0; a < 3; ++a) {
        string line = cell(names[a], 18) + cell(bigO[a], 12);
        for (int s = 0; s < 3; ++s) {
            int n = sizes[s];
            int* arr = new int[n];
            for (int i = 0; i < n; ++i) arr[i] = rand() % 100000;
            SortStats st;
            if (a == 0) bubbleSort(arr, n, st);
            else if (a == 1) insertionSort(arr, n, st);
            else mergeSort(arr, n, st);
            delete[] arr;
            string c = to_string(st.comparisons) + ", " + usOrMs(st.micros);
            line += (s < 2) ? cell(c, 22) : c;
        }
        ui::print(x, y + 4 + a * 2, line, C_WHITE);
    }
    ui::print(x, y + 12, "Going from n = 1000 to n = 5000 (5x more data):", C_GRAY);
    ui::print(x, y + 13, "  - Bubble / Insertion sort do roughly 25x more work (quadratic growth).", C_GRAY);
    ui::print(x, y + 14, "  - Merge sort does only about 6x more work (n log n growth).", C_GRAY);
    ui::waitForKey("Press any key for the next page...");
}

//  page 2: searching 
inline void analysisSearching() {
    ui::clearScreen();
    ui::banner();
    ui::center(5, "2/4   SEARCHING  (20,000 items, 1,000 random lookups)", C_LGREEN);
    const int n = 20000, lookups = 1000;
    int* arr = new int[n];
    HashMap<int> map;
    for (int i = 0; i < n; ++i) { arr[i] = i * 2; map.put(to_string(i * 2), i); }

    int* keys = new int[lookups];
    for (int i = 0; i < lookups; ++i) keys[i] = (rand() % n) * 2;

    // linear search
    long long linCmp = 0; Stopwatch s1;
    for (int q = 0; q < lookups; ++q)
        for (int i = 0; i < n; ++i) { linCmp++; if (arr[i] == keys[q]) break; }
    double linUs = s1.micros();

    // binary search
    long long binCmp = 0; Stopwatch s2;
    for (int q = 0; q < lookups; ++q) binarySearchInt(arr, n, keys[q], binCmp);
    double binUs = s2.micros();

    // hash map
    long long found = 0; Stopwatch s3;
    for (int q = 0; q < lookups; ++q) if (map.get(to_string(keys[q])) != nullptr) found++;
    double hashUs = s3.micros();

    int x = 6, y = 8;
    ui::print(x, y, cell("Method", 22) + cell("Complexity", 14) + cell("Total comparisons", 22) + "Time", C_LYELLOW);
    ui::print(x, y + 1, ui::repeat(LINE_H, 80), C_GRAY);
    ui::print(x, y + 3, cell("Linear search (array)", 22) + cell("O(n)", 14) + cell(to_string(linCmp), 22) + usOrMs(linUs), C_WHITE);
    ui::print(x, y + 5, cell("Binary search (sorted)", 22) + cell("O(log n)", 14) + cell(to_string(binCmp), 22) + usOrMs(binUs), C_WHITE);
    ui::print(x, y + 7, cell("Hash map lookup", 22) + cell("O(1) average", 14) + cell("~1 bucket each", 22) + usOrMs(hashUs), C_WHITE);
    ui::print(x, y + 10, "Hash map: " + to_string(map.size()) + " keys, " + to_string(map.bucketCount()) +
        " buckets, longest chain = " + to_string(map.longestChain()) + "  (all " + to_string(found) + " keys found)", C_GRAY);
    delete[] arr; delete[] keys;
    ui::waitForKey("Press any key for the next page...");
}

// page 3: path finding 
inline void analysisPathfinding() {
    ui::clearScreen();
    ui::banner();
    ui::center(5, "3/4   MAZE SOLVING  (same maze, three solvers)", C_LGREEN);
    const int sizes[4] = { 5, 10, 15, 30 };
    int x = 6, y = 8;
    ui::print(x, y, cell("Maze", 9) + cell("Solver", 26) + cell("Nodes visited", 15) + cell("Path length", 13) + "Time", C_LYELLOW);
    ui::print(x, y + 1, ui::repeat(LINE_H, 80), C_GRAY);

    int row = y + 2;
    for (int s = 0; s < 4; ++s) {
        int n = sizes[s];
        Graph* g = Graph::createSolvable(n, n);
        string label = to_string(n) + "x" + to_string(n);

        Stopwatch a;
        g->dijkstra();
        double tA = a.micros();
        ui::print(x, row++, cell(label, 9) + cell("Dijkstra/BFS + queue", 26) + cell(to_string(g->lastVisited), 15) +
            cell(to_string(g->shortestPathSteps()), 13) + usOrMs(tA), C_LGREEN);

        long long v = 0; int len = 0;
        Stopwatch b;
        g->solveDfsRecursive(v, len);
        double tB = b.micros();
        ui::print(x, row++, cell("", 9) + cell("DFS recursive", 26) + cell(to_string(v), 15) + cell(to_string(len), 13) + usOrMs(tB), C_WHITE);

        Stopwatch c;
        g->solveDfsIterative(v, len);
        double tC = c.micros();
        ui::print(x, row++, cell("", 9) + cell("DFS array-stack", 26) + cell(to_string(v), 15) + cell(to_string(len), 13) + usOrMs(tC), C_WHITE);
        row++;
        delete g;
    }
    ui::print(x, row + 1, "All three are O(V + E).  Only Dijkstra/BFS guarantees the SHORTEST path;", C_GRAY);
    ui::print(x, row + 2, "DFS finds a path quickly but it is usually much longer.", C_GRAY);
    ui::waitForKey("Press any key for the last page...");
}

// page 4: reference table 
inline void analysisCheatSheet() {
    ui::clearScreen();
    ui::banner();
    ui::center(5, "4/4   COMPLEXITY OF THE DATA STRUCTURES USED IN THIS PROJECT", C_LGREEN);
    int x = 6, y = 8;
    ui::print(x, y, cell("Structure / algorithm", 36) + cell("Operation", 22) + cell("Time", 16) + "Used for", C_LYELLOW);
    ui::print(x, y + 1, ui::repeat(LINE_H, 98), C_GRAY);
    const char* rows[][4] = {
        {"Singly linked list",        "insert at head",      "O(1)",          "event penalties"},
        {"Doubly linked list",        "append / walk both ways", "O(1) / O(n)", "move replay"},
        {"Circular linked list",      "next",                "O(1)",          "difficulty selector"},
        {"Linked stack / queue",      "push, pop, enqueue",  "O(1)",          "shortest path, BFS"},
        {"Array stack",               "push (amortised)",    "O(1)",          "iterative DFS"},
        {"Array (circular) queue",    "enqueue, dequeue",    "O(1)",          "recent-events log"},
        {"Graph (adjacency links)",   "BFS / DFS",           "O(V + E)",      "maze + solvers"},
        {"Binary search tree",        "insert / rank",       "O(log n) avg",  "score ranking"},
        {"Hash map (chaining)",       "get / put",           "O(1) average",  "player statistics"},
        {"Bubble / Insertion sort",   "sort",                "O(n^2)",        "leaderboard"},
        {"Merge sort (recursive)",    "sort",                "O(n log n)",    "leaderboard"},
        {"Linear / binary search",    "find",                "O(n) / O(log n)", "leaderboard"},
        {"File handling",             "append / read score", "O(1) / O(n)",   "score files"},
    };
    for (int i = 0; i < 13; ++i)
        ui::print(x, y + 2 + i, cell(rows[i][0], 36) + cell(rows[i][1], 22) + cell(rows[i][2], 16) + rows[i][3], i % 2 ? C_WHITE : C_LCYAN);
    ui::waitForKey("Press any key to go back...");
}

inline void showAnalysis() {
    ui::print(0, 0, "", C_WHITE);
    analysisSorting();
    analysisSearching();
    analysisPathfinding();
    analysisCheatSheet();
}
