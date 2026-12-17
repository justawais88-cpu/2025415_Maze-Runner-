#pragma once

//  Game.h  -  Manual mode, Automatic mode, difficulty selector, results, replay

#include <string>
#include <chrono>
#include "UI.h"
#include "Maze.h"
#include "Queue.h"
#include "Stack.h"
#include "LinkedList.h"
#include "Leaderboard.h"
using namespace std;

const int MAZE_X = 2;
const int MAZE_Y = 5;
const int HUD_W = 40;

// difficulty selector (circular linked list) 
inline DifficultyNode* selectDifficulty(DifficultyCarousel& car) {
    ui::clearScreen();
    ui::banner();
    ui::center(6, "Select difficulty", C_LGREEN);
    const string desc[3] = { "Small maze - a quick warm-up", "Bigger maze - more walls and traps", "Large maze - for real runners" };

    while (true) {
        DifficultyNode* n = car.head();
        int x = (ui::width() - (car.size() * 24)) / 2;
        for (int i = 0; i < car.size(); ++i, n = n->next) {
            string label = n->name + "  " + to_string(n->size) + "x" + to_string(n->size);
            ui::print(x + i * 24, 10, ui::pad("   " + label, 22), n == car.selected() ? 0x2F : C_WHITE);
        }
        ui::print(0, 13, string(ui::width(), ' '), C_WHITE);
        ui::center(13, desc[car.selected()->id - 1], C_LCYAN);
        ui::footer("Left/Right: change (wraps around)     Enter: start     Esc: back");

        int k = ui::readKey();
        if (k == K_LEFT || k == 'a' || k == 'A')       car.previous();
        else if (k == K_RIGHT || k == 'd' || k == 'D') car.next();
        else if (k >= '1' && k <= '3') { while (car.selected()->id != k - '0') car.next(); }
        else if (k == K_ENTER) return car.selected();
        else if (k == K_ESC) return nullptr;
    }
}

inline string askPlayerName() {
    ui::clearScreen();
    ui::banner();
    ui::center(8, "Enter your name (max 15 characters)", C_LYELLOW);
    int x = ui::width() / 2 - 10;
    ui::print(x - 2, 10, "> ", C_LGREEN);
    string name = ui::trim(ui::readLine(x, 10, C_BWHITE));
    if (name.empty()) name = "Player";
    if (name.size() > 15) name = name.substr(0, 15);
    return name;
}

// HUD (the info panel on the right of the maze) 
inline void drawHudFrame(int hx, const string& player, const string& level, const string& mode, bool manual) {
    ui::print(hx, 5, ui::pad("Player   : " + player, HUD_W), C_BWHITE);
    ui::print(hx, 6, ui::pad("Level    : " + level, HUD_W), C_BWHITE);
    ui::print(hx, 7, ui::pad("Mode     : " + mode, HUD_W), C_BWHITE);

    ui::print(hx, 14, "LEGEND", C_LYELLOW);
    ui::print(hx, 15, "C", 0xE0);  ui::print(hx + 2, 15, "You", C_WHITE);
    ui::print(hx + 12, 15, "S", C_LCYAN);    ui::print(hx + 14, 15, "Start", C_WHITE);
    ui::print(hx + 24, 15, "F", C_LMAGENTA); ui::print(hx + 26, 15, "Finish", C_WHITE);
    ui::print(hx, 16, "O", C_LRED);   ui::print(hx + 2, 16, "Obstacle (+2 s)", C_WHITE);
    ui::print(hx + 24, 16, "P", C_LGREEN); ui::print(hx + 26, 16, "Power-up (-2 s)", C_WHITE);

    ui::print(hx, 18, manual ? "CONTROLS" : "AUTOPILOT", C_LYELLOW);
    if (manual) {
        ui::print(hx, 19, "Arrow keys / W A S D  : move", C_WHITE);
        ui::print(hx, 20, "X or Esc              : quit run", C_WHITE);
    }
    else {
        ui::print(hx, 19, "Follows the shortest path found", C_WHITE);
        ui::print(hx, 20, "with Dijkstra.  Esc: stop", C_WHITE);
    }
    ui::print(hx, 22, "RECENT EVENTS", C_LYELLOW);
}

inline void drawLog(int hx, const ArrayQueue<string>& log) {
    for (int i = 0; i < 4; ++i) {
        string s = (i < log.size()) ? "- " + log.at(log.size() - 1 - i) : "";   // newest first
        ui::print(hx, 23 + i, ui::pad(s, HUD_W), i == 0 ? C_LGREEN : C_GRAY);
    }
}

inline void logEvent(ArrayQueue<string>& log, const string& msg) {
    if (log.isFull()) { string dropped; log.dequeue(dropped); }   // oldest message falls out
    log.enqueue(msg);
}

// replay (walks the doubly linked list forward, then backward) 
inline void replayRun(Graph& g, MoveHistory& history) {
    ui::clearScreen();
    ui::banner();
    ui::center(5, "R E P L A Y", C_LGREEN);
    int ox = (ui::width() - g.drawnWidth()) / 2;
    g.resetRun();
    g.printGraph(ox, 7);
    ui::footer("Any key: skip");

    int i = 0;
    bool skipped = false;
    for (MoveNode* m = history.first(); m != nullptr; m = m->next) {      // forward
        if (_kbhit()) { ui::readKey(); skipped = true; }
        if (!skipped) Sleep(120);
        g.MoveCar(m->direction);
        i++;
        if (!skipped) {
            g.printGraph(ox, 7);
            ui::center(7 + g.drawnHeight() + 1, "Move " + to_string(i) + " / " + to_string(history.size()) + "   ", C_WHITE);
        }
    }
    g.printGraph(ox, 7);
    int y = 7 + g.drawnHeight() + 1;
    ui::center(y, "Move " + to_string(i) + " / " + to_string(history.size()) + "   ", C_WHITE);

    string last = "Last moves (newest first): ";                         // backward
    int shown = 0;
    for (MoveNode* m = history.last(); m != nullptr && shown < 8; m = m->prev, ++shown) last += m->direction + " ";
    ui::center(y + 2, last, C_LCYAN);
    ui::waitForKey();
}

// results screen 
inline void showResults(Graph& g, MoveHistory& history, const string& player, const DifficultyNode* diff,
    double total, double baseTime, int obstacles, int powerups, int steps, int optimal,
    int rank, int totalInDiff, bool personalBest, bool saved) {
    while (true) {
        ui::clearScreen();
        ui::banner();
        ui::center(6, "F I N I S H E D !", C_LGREEN);
        int w = 54, x = (ui::width() - w) / 2;
        ui::box(x, 8, w, 17, C_GRAY);
        int tx = x + 4, y = 10;
        ui::print(tx, y++, "Player      : " + player, C_BWHITE);
        ui::print(tx, y++, "Level       : " + diff->name + " (" + to_string(diff->size) + "x" + to_string(diff->size) + ")", C_BWHITE);
        y++;
        ui::print(tx, y++, "Running time: " + fmtTime(baseTime), C_WHITE);
        ui::print(tx, y++, "Obstacles   : " + to_string(obstacles) + " x +2 s = +" + to_string(obstacles * 2) + " s", C_LRED);
        ui::print(tx, y++, "Power-ups   : " + to_string(powerups) + " x -2 s = -" + to_string(powerups * 2) + " s", C_LGREEN);
        ui::print(tx, y++, "FINAL TIME  : " + fmtTime(total), C_LYELLOW);
        y++;
        int eff = steps > 0 ? (optimal * 100) / steps : 100;
        ui::print(tx, y++, "Steps       : " + to_string(steps) + "  (shortest possible: " + to_string(optimal) + ", efficiency " + to_string(eff) + "%)", C_WHITE);
        ui::print(tx, y++, "Rank        : #" + to_string(rank) + " of " + to_string(totalInDiff) + " on " + diff->name, C_LCYAN);
        if (personalBest) ui::print(tx, y++, "*** New personal best! ***", C_LYELLOW);
        if (!saved) ui::print(tx, y++, "(could not write the score file)", C_LRED);

        ui::footer("R: replay your run     L: leaderboard     Enter: main menu");
        int k = ui::readKey();
        if (k == 'r' || k == 'R') replayRun(g, history);
        else if (k == 'l' || k == 'L') showLeaderboard();
        else if (k == K_ENTER || k == K_ESC) return;
    }
}

//  MANUAL MODE

inline void playManual(DifficultyCarousel& carousel) {
    string player = askPlayerName();
    DifficultyNode* diff = selectDifficulty(carousel);
    if (diff == nullptr) return;

    ui::clearScreen();
    ui::banner();
    ui::center(10, "Building your maze...", C_LGREEN);
    Graph* g = Graph::createSolvable(diff->size, diff->size);
    int optimal = g->shortestPathSteps();

    string level = diff->name + " (" + to_string(diff->size) + "x" + to_string(diff->size) + ")";
    int hx = MAZE_X + g->drawnWidth() + 6;

    ui::clearScreen();
    ui::banner();
    g->printGraph(MAZE_X, MAZE_Y);
    drawHudFrame(hx, player, level, "Manual", true);

    EventTracker events;            // singly linked list: obstacle / power-up penalties
    MoveHistory history;            // doubly linked list: every move
    ArrayQueue<string> log(4);      // array queue: last 4 messages
    int steps = 0, obstacles = 0, powerups = 0;
    bool finished = false, quit = false;

    logEvent(log, "Reach the F - good luck!");
    drawLog(hx, log);

    chrono::high_resolution_clock::time_point startTime = chrono::high_resolution_clock::now();
    double lastShown = -1;

    while (!finished && !quit) {
        chrono::duration<double> run = chrono::high_resolution_clock::now() - startTime;
        double now = run.count() + events.calculateDuration().count();
        if (now < 0) now = 0;

        if (now - lastShown >= 0.1 || lastShown < 0) {      // live clock + counters
            ui::print(hx, 9, ui::pad("Time     : " + fmtTime(now), HUD_W), C_LYELLOW);
            ui::print(hx, 10, ui::pad("Steps    : " + to_string(steps) + "   (shortest possible: " + to_string(optimal) + ")", HUD_W), C_WHITE);
            ui::print(hx, 11, ui::pad("Obstacles: " + to_string(obstacles) + "   (+" + to_string(obstacles * 2) + " s)", HUD_W), C_LRED);
            ui::print(hx, 12, ui::pad("Power-ups: " + to_string(powerups) + "   (-" + to_string(powerups * 2) + " s)", HUD_W), C_LGREEN);
            lastShown = now;
        }

        if (!_kbhit()) { Sleep(20); continue; }             // nothing pressed: keep the clock running

        int k = ui::readKey();                              // (arrow keys are decoded properly here)
        string dir = "";
        if (k == K_UP || k == 'w' || k == 'W')         dir = "up";
        else if (k == K_DOWN || k == 's' || k == 'S')  dir = "down";
        else if (k == K_LEFT || k == 'a' || k == 'A')  dir = "left";
        else if (k == K_RIGHT || k == 'd' || k == 'D') dir = "right";
        else if (k == 'x' || k == 'X' || k == K_ESC)   { quit = true; continue; }
        if (dir.empty()) continue;

        if (g->MoveCar(dir)) {
            steps++;
            history.addMove(dir);
            if (g->isAtFinish()) {
                finished = true;
                logEvent(log, "You reached the finish!");
            }
            else if (g->isAtObstacle()) {
                events.addEvent("obstacle");
                obstacles++;
                logEvent(log, "Obstacle!  +2 seconds");
            }
            else if (g->isAtPowerup()) {
                events.addEvent("powerup");
                g->consumePowerup();                         // each power-up can be collected once
                powerups++;
                logEvent(log, "Power-up!  -2 seconds");
            }
        }
        else {
            logEvent(log, "Wall - you can't go " + dir);
        }
        g->printGraph(MAZE_X, MAZE_Y);
        drawLog(hx, log);
        lastShown = -1;                                      // force HUD refresh
    }

    chrono::duration<double> run = chrono::high_resolution_clock::now() - startTime;
    double baseTime = run.count();
    double total = baseTime + events.calculateDuration().count();
    if (total < 0) total = 0;

    if (quit) {
        ui::center(MAZE_Y + g->drawnHeight() + 2, "Run abandoned - no score saved.", C_LRED);
        ui::waitForKey();
        delete g;
        return;
    }

    // save + rank 
    ScoreEntry entry(player, total, diff->name);
    Leaderboard lb;
    lb.load();
    PlayerStats* prev = lb.findPlayer(player);                 // hash map lookup
    bool personalBest = (prev == nullptr) || (total < prev->bestTime);
    bool saved = Leaderboard::saveEntry(entry, diff->id);      // file handling
    lb.add(entry);
    int totalInDiff = 0;
    int rank = lb.rankOf(entry, totalInDiff);                  // binary search tree

    Sleep(600);
    showResults(*g, history, player, diff, total, baseTime, obstacles, powerups, steps, optimal, rank, totalInDiff, personalBest, saved);
    delete g;
}

//  AUTOMATIC MODE
inline void playAutomatic(DifficultyCarousel& carousel) {
    DifficultyNode* diff = selectDifficulty(carousel);
    if (diff == nullptr) return;

    ui::clearScreen();
    ui::banner();
    ui::center(10, "Building maze and running Dijkstra...", C_LGREEN);
    Graph* g = Graph::createSolvable(diff->size, diff->size);
    g->findShortestPath();                       // fills the linked-list stack with the route
    int total = g->shortestPathSteps();

    string level = diff->name + " (" + to_string(diff->size) + "x" + to_string(diff->size) + ")";
    int hx = MAZE_X + g->drawnWidth() + 6;
    ui::clearScreen();
    ui::banner();
    g->printGraph(MAZE_X, MAZE_Y);
    drawHudFrame(hx, "Autopilot", level, "Automatic", false);

    ArrayQueue<string> log(4);
    int step = 0, obstacles = 0, powerups = 0;
    bool aborted = false;
    logEvent(log, "Shortest path: " + to_string(total) + " steps");
    drawLog(hx, log);

    while (!g->shortestPathStack.isEmpty() && !aborted) {
        string dir = g->shortestPathStack.pop();
        if (!g->MoveCar(dir)) continue;
        step++;
        if (g->isAtObstacle()) { obstacles++; logEvent(log, "Drove through an obstacle"); }
        else if (g->isAtPowerup()) { powerups++; g->consumePowerup(); logEvent(log, "Collected a power-up"); }
        g->printGraph(MAZE_X, MAZE_Y);
        ui::print(hx, 9, ui::pad("Step     : " + to_string(step) + " / " + to_string(total), HUD_W), C_LYELLOW);
        ui::print(hx, 10, ui::pad("Obstacles: " + to_string(obstacles), HUD_W), C_LRED);
        ui::print(hx, 11, ui::pad("Power-ups: " + to_string(powerups), HUD_W), C_LGREEN);
        drawLog(hx, log);

        for (int i = 0; i < 6; ++i) {                     // ~300 ms per step, Esc stops it
            Sleep(50);
            if (_kbhit() && ui::readKey() == K_ESC) { aborted = true; break; }
        }
    }

    int y = 28;
    if (aborted) {
        ui::print(hx, y, "Autopilot stopped.", C_LRED);
    }
    else {
        ui::print(hx, y, "Arrived at the finish!", C_LGREEN);
        long long visitedRec = 0, visitedIt = 0; int lenRec = 0, lenIt = 0;
        g->solveDfsRecursive(visitedRec, lenRec);
        g->solveDfsIterative(visitedIt, lenIt);
        ui::print(hx, y + 2, "Algorithm comparison on this maze:", C_LYELLOW);
        ui::print(hx, y + 3, ui::pad("Dijkstra  : " + to_string(total) + " steps (shortest)", HUD_W), C_WHITE);
        ui::print(hx, y + 4, ui::pad("DFS (rec.) : " + to_string(lenRec) + " steps, " + to_string(visitedRec) + " nodes visited", HUD_W), C_WHITE);
        ui::print(hx, y + 5, ui::pad("DFS (stack): " + to_string(lenIt) + " steps, " + to_string(visitedIt) + " nodes visited", HUD_W), C_WHITE);
    }
    ui::waitForKey();
    delete g;
}
