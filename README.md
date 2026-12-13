# Maze Runner

A Windows console maze game built entirely on **Data Structures \& Algorithms**.
Drive a car from the start cell **S** to the finish cell **F** through a randomly generated maze, dodge the traps, grab the power-ups, and climb the leaderboard. An autopilot can also solve the maze for you.

**Course:** Data Structures \& Algorithms (CS-214-F26), GIK Institute
**Instructor:** Dr. Qamar Abbas
**Author:** M.Awais Sharif - 2025415 - BS (CS)



## Features

* **Manual Mode** - drive the car with the Arrow keys or W/A/S/D against a live clock.

  * Obstacle `O`: **+2 seconds**
  * Power-up `P`: **-2 seconds** (can be collected once)
  * Live HUD with steps, obstacles, power-ups and a "recent events" log
  * Final time, efficiency (shortest steps / your steps) and rank at the finish
* **Replay** - watch your finished run forward, then see the last moves backward.
* **Automatic Mode** - the autopilot follows the shortest path (Dijkstra/BFS), then compares it with recursive and iterative DFS.
* **Difficulty selector** - Easy (5x5), Medium (10x10), Hard (15x15), wraps around.
* **Leaderboard** - scores saved to files; sort with Bubble, Insertion, Merge sort or a BST; search players; rank any time.
* **Algorithm Analysis** - four screens showing measured comparisons and time next to the theoretical Big-O.

## Data Structures and Algorithms Used

|Concept|Where it is used|File|
|-|-|-|
|Arrays|Score array, 2D maze grid, sorting and searching|`Leaderboard.h`, `Maze.h`, `Sorting.h`|
|Singly linked list|Obstacle / power-up event tracker|`LinkedList.h`|
|Doubly linked list|Move history (replay forward and backward)|`LinkedList.h`|
|Circular linked list|Difficulty selector|`LinkedList.h`|
|Stack (linked list)|Shortest path directions|`Stack.h`|
|Stack (array)|Iterative DFS|`Stack.h`|
|Queue (linked list)|Dijkstra / BFS|`Queue.h`|
|Queue (array, circular)|Recent events log|`Queue.h`|
|Recursion|DFS, merge sort, binary search, BST operations|`Maze.h`, `Sorting.h`, `Tree.h`|
|Sorting|Bubble, Insertion, Merge|`Sorting.h`|
|Searching|Linear search, recursive binary search|`Sorting.h`|
|Graph|The maze (nodes with 4 links)|`Maze.h`|
|Binary search tree|Score ranking and sorting|`Tree.h`|
|Hash map|Player statistics (separate chaining, rehashing)|`HashMap.h`|
|File handling|Saving and loading scores|`Leaderboard.h`|
|Time complexity analysis|Analysis screens|`Analysis.h`|

No STL containers (`vector`, `map`, `stack`, `queue`, `list`) are used. Every structure is implemented from scratch.

## Time Complexity Summary

|Structure / Algorithm|Operation|Time|
|-|-|-|
|Linked list (all types)|insert at head / append|O(1)|
|Linked stack / queue|push, pop, enqueue, dequeue|O(1)|
|Array stack|push|O(1) amortised|
|Graph BFS / Dijkstra / DFS|search|O(V + E)|
|Bubble / Insertion sort|sort|O(n^2)|
|Merge sort|sort|O(n log n)|
|Linear search|find|O(n)|
|Binary search|find|O(log n)|
|Hash map|get / put|O(1) average|
|Binary search tree|insert / rank|O(log n) average, O(n) worst|

## Project Structure



Main.cpp        Entry point, splash screen, main menu
UI.h            Console helpers (colours, cursor, boxes, menu, keys)
Game.h          Manual mode, automatic mode, results, replay
Maze.h          Graph (maze), BFS/Dijkstra, DFS solvers
Queue.h         Node, linked queue, string queue, array queue
Stack.h         Linked stack, array stack
LinkedList.h    Singly, doubly and circular linked lists
Sorting.h       Sorting and searching algorithms
HashMap.h       Hash map with separate chaining
Tree.h          Binary search tree
Leaderboard.h   File handling, statistics, leaderboard screen
Analysis.h      Time complexity analysis screens



## How to Build and Run

The game uses the Windows console API (`Windows.h`, `conio.h`), so it runs on **Windows only**.

**Visual Studio**

1. Create an empty C++ Console project.
2. Add all the `.h` files and `Main.cpp` to the project.
3. Build and run.

**MinGW g++ (command line)**
g++ Main.cpp -o MazeRunner.exe
MazeRunner.exe



Run it in the classic Command Prompt window for the best result (the game resizes the console to 110 x 46 and uses box-drawing characters).

## Controls

|Screen|Keys|
|-|-|
|Menus|Up/Down or W/S, number keys, Enter, Esc|
|Difficulty|Left/Right (wraps around), 1-3, Enter, Esc|
|Playing|Arrow keys or W/A/S/D to move, X or Esc to quit the run|
|Results|R replay, L leaderboard, Enter main menu|
|Leaderboard|Left/Right difficulty, 1-4 sort method, S search player, T rank a time, Esc back|

## Score Files

Finished runs are appended to `time\\\_scores\\\_1\\\_1.txt` (Easy), `time\\\_scores\\\_1\\\_2.txt` (Medium) and `time\\\_scores\\\_1\\\_3.txt` (Hard):



Player Name: <name>
Time: <seconds> seconds
Difficulty: <Easy|Medium|Hard>



## Limitations

* Windows only.
* Mazes use random edges, so most mazes have several routes.
* The BST is not self-balancing (worst case O(n) for sorted input).

## Author

M.Awais Sharif - 2025415

