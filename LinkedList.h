#pragma once
#include <iostream>
#include <string>
#include <chrono>
#include <thread>

using namespace std;

//  1) SINGLY LINKED LIST  -  EventTracker
//     Records obstacle / power-up events so the time penalties can be applied.
//     addEvent O(1) (insert at head)    calculateDuration O(n)

struct EventNode {
    string eventType;  // "powerup" or "obstacle"
    chrono::high_resolution_clock::time_point eventTime;  // time when the event occurred
    EventNode* next;
};

class EventTracker {
private:
    EventNode* head;
    EventTracker(const EventTracker&);
    EventTracker& operator=(const EventTracker&);
public:
    EventTracker() { head = nullptr; }
    ~EventTracker() { freeEventList(); }

    void addEvent(string eventType) {
        EventNode* newNode = new EventNode;
        newNode->eventType = eventType;
        newNode->eventTime = chrono::high_resolution_clock::now();
        newNode->next = head;
        head = newNode;         // latest in front
    }

    // +2 seconds per obstacle, -2 seconds per power-up
    chrono::duration<double> calculateDuration() {
        int obscount = 0;
        int powcount = 0;

        EventNode* currentEvent = head;
        while (currentEvent != nullptr) {
            if (currentEvent->eventType == "obstacle") obscount++;
            if (currentEvent->eventType == "powerup")  powcount++;
            currentEvent = currentEvent->next;
        }

        chrono::duration<double> duration = chrono::duration<double>::zero();
        duration = duration + chrono::seconds(obscount * 2);
        duration = duration - chrono::seconds(powcount * 2);
        return duration;
    }

    void freeEventList() {
        EventNode* currentEvent = head;
        while (currentEvent != nullptr) {
            EventNode* nextEvent = currentEvent->next;
            delete currentEvent;
            currentEvent = nextEvent;
        }
        head = nullptr;   // safe to call twice (destructor calls it again)
    }
};

//  2) DOUBLY LINKED LIST  -  MoveHistory
//     Every successful move of the car is appended at the tail.  Because each
//     node knows both neighbours we can walk the run FORWARD (replay) or
//     BACKWARD (show the most recent moves first).
//     addMove O(1)   forward / backward traversal O(n)
struct MoveNode {
    string direction;
    MoveNode* prev;
    MoveNode* next;
};

class MoveHistory {
private:
    MoveNode* head;
    MoveNode* tail;
    int count;
    MoveHistory(const MoveHistory&);
    MoveHistory& operator=(const MoveHistory&);
public:
    MoveHistory() { head = tail = nullptr; count = 0; }
    ~MoveHistory() { clear(); }

    void addMove(const string& dir) {
        MoveNode* n = new MoveNode;
        n->direction = dir;
        n->next = nullptr;
        n->prev = tail;
        if (tail != nullptr) tail->next = n;
        else head = n;
        tail = n;
        count++;
    }

    int size() const { return count; }
    MoveNode* first() const { return head; }   // start of run  (follow ->next)
    MoveNode* last() const { return tail; }    // end of run    (follow ->prev)

    void clear() {
        while (head != nullptr) {
            MoveNode* nx = head->next;
            delete head;
            head = nx;
        }
        tail = nullptr;
        count = 0;
    }
};


//  3) CIRCULAR LINKED LIST  -  DifficultyCarousel
//     The difficulty selector: pressing Right after "Hard" wraps around to
//     "Easy" again (and Left from "Easy" goes to "Hard").
//     add O(1)   next O(1)   previous O(n) (singly linked, so we walk round)
struct DifficultyNode {
    string name;
    int size;               // grid is size x size
    int id;                 // 1 = easy, 2 = medium, 3 = hard (used in the score file name)
    DifficultyNode* next;
};

class DifficultyCarousel {
private:
    DifficultyNode* tail;      // tail->next is the head, which makes the list circular
    DifficultyNode* current;
    int count;
    DifficultyCarousel(const DifficultyCarousel&);
    DifficultyCarousel& operator=(const DifficultyCarousel&);
public:
    DifficultyCarousel() { tail = current = nullptr; count = 0; }
    ~DifficultyCarousel() {
        if (tail == nullptr) return;
        DifficultyNode* n = tail->next;
        tail->next = nullptr;            // break the circle, then delete as a normal list
        while (n != nullptr) {
            DifficultyNode* nx = n->next;
            delete n;
            n = nx;
        }
    }

    void add(const string& name, int size, int id) {
        DifficultyNode* n = new DifficultyNode;
        n->name = name; n->size = size; n->id = id;
        if (tail == nullptr) {
            n->next = n;            // a single node points to itself
            tail = current = n;
        }
        else {
            n->next = tail->next;   // new node -> head
            tail->next = n;         // old tail -> new node
            tail = n;
        }
        count++;
    }

    int size() const { return count; }
    DifficultyNode* selected() const { return current; }
    DifficultyNode* head() const { return tail == nullptr ? nullptr : tail->next; }

    void next() { if (current) current = current->next; }

    void previous() {
        if (!current) return;
        DifficultyNode* p = current;
        while (p->next != current) p = p->next;   // walk all the way round
        current = p;
    }
};
