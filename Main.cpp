//  MAZE RUNNER
//  A console maze game built on data structures & algorithms:
//    Graph (maze) .......... Maze.h         Linked lists ........ LinkedList.h
//    Stacks & queues ....... Stack.h/Queue.h Sorting/searching ... Sorting.h
//    Hash map .............. HashMap.h      Binary search tree .. Tree.h
//    File handling ......... Leaderboard.h  Complexity analysis . Analysis.h
//    Game modes ............ Game.h         Console helpers ..... UI.h

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

#include "UI.h"
#include "Maze.h"
#include "Queue.h"
#include "Stack.h"
#include "LinkedList.h"
#include "Sorting.h"
#include "HashMap.h"
#include "Tree.h"
#include "Leaderboard.h"
#include "Analysis.h"
#include "Game.h"

using namespace std;

static void splashScreen() {
    ui::clearScreen();
    ui::banner();
    ui::center(7, "Find your way from  S  to  F  - dodge the traps, grab the power-ups!", C_WHITE);

    ui::center(14, "Loading...", C_LGREEN);
    int barW = 30;
    int x = (ui::width() - barW) / 2;
    ui::print(x, 16, string(barW, (char)177), C_GRAY);
    ui::setColor(C_LCYAN);
    ui::gotoxy(x, 16);
    for (int i = 0; i < barW; ++i) { cout << (char)219; Sleep(40); }

    ui::waitForKey("Press any key to start");
}

int main() {
    srand((unsigned)time(nullptr));
    ui::init();

    // Difficulty selector: a circular linked list (Easy -> Medium -> Hard -> Easy ...)
    DifficultyCarousel carousel;
    carousel.add("Easy", 5, 1);
    carousel.add("Medium", 10, 2);
    carousel.add("Hard", 15, 3);

    splashScreen();

    const string items[5] = { "Manual Mode", "Automatic Mode", "Leaderboard", "Algorithm Analysis", "Exit" };
    int sel = 0;
    while (true) {
        sel = ui::menu("MAIN MENU", items, 5, sel);
        if (sel == 0)      playManual(carousel);
        else if (sel == 1) playAutomatic(carousel);
        else if (sel == 2) showLeaderboard();
        else if (sel == 3) showAnalysis();
        else if (sel == 4 || sel == -1) break;
    }

    ui::clearScreen();
    ui::banner();
    ui::center(8, "Thanks for playing Maze Runner!", C_LGREEN);
    ui::gotoxy(0, 12);
    ui::setColor(C_WHITE);
    ui::showCursor(true);
    return 0;
}
