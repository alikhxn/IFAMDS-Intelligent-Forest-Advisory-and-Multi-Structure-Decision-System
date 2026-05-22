/*
IFAMDS — Department 2: Event Memory and Temporal Layer
File: EventMemory.h
Purpose: Linked-list-based event storage.
L1-L3:  Singly Linked (Raw, Verified, Anomaly)
L4-L6:  Doubly Linked (Forward/Backward Correction,
State Synchronization)
L7-L10: Circular Linked (Local, System-wide,
Emergency, Stability Monitoring Loops)

Time Complexities:
- Insert (head/tail): O(1) / O(n)
- Forward traversal:  O(n)
- Backward traversal: O(n) [doubly linked only]
- Search by zone:     O(n)
*/

#ifndef EVENT_MEMORY_H
#define EVENT_MEMORY_H

#include "../core/types.h"

//  NODE DEFINITIONS    

// Node for Singly Linked Lists (L1, L2, L3)
struct SinglyNode {
    Event data;
    SinglyNode* next;

    SinglyNode() : next(nullptr) {}
    SinglyNode(Event e) : data(e), next(nullptr) {}
};

// Node for Doubly Linked Lists (L4, L5, L6)
struct DoublyNode {
    Event data;
    DoublyNode* next;
    DoublyNode* prev;

    DoublyNode() : next(nullptr), prev(nullptr) {}
    DoublyNode(Event e) : data(e), next(nullptr), prev(nullptr) {}
};

// Node for Circular Linked Lists (L7, L8, L9, L10)
struct CircularNode {
    Event data;
    CircularNode* next;

    CircularNode() : next(nullptr) {}
    CircularNode(Event e) : data(e), next(nullptr) {}
};

// MAIN CLASS

class EventMemory {
private:
    // ---- L1: Raw Event Stream (Singly Linked) ----
    SinglyNode* rawHead;
    int rawCount;

    // ---- L2: Verified Event Stream (Singly Linked) ----
    SinglyNode* verifiedHead;
    int verifiedCount;

    // ---- L3: Anomaly Event Stream (Singly Linked) ----
    SinglyNode* anomalyHead;
    int anomalyCount;

    // ---- L4: Forward Correction Chain (Doubly Linked) ----
    DoublyNode* forwardHead;
    DoublyNode* forwardTail;

    // ---- L5: Backward Correction Chain (Doubly Linked) ----
    DoublyNode* backwardHead;
    DoublyNode* backwardTail;

    // ---- L6: State Synchronization Chain (Doubly Linked) ----
    DoublyNode* syncHead;
    DoublyNode* syncTail;

    // ---- L7: Local Monitoring Loop (Circular) ----
    CircularNode* localLoopHead;
    int localLoopSize;

    // ---- L8: System-Wide Monitoring Loop (Circular) ----
    CircularNode* systemLoopHead;
    int systemLoopSize;

    // ---- L9: Emergency Monitoring Loop (Circular) ----
    CircularNode* emergencyLoopHead;
    int emergencyLoopSize;

    // ---- L10: Stability Monitoring Loop (Circular) ----
    CircularNode* stabilityLoopHead;
    int stabilityLoopSize;

public:
    EventMemory();
    ~EventMemory();

    // SINGLY LINKED LIST OPERATIONS (L1-L3)

    // L1: Store raw sensor event — O(1) insert at head
    void storeRawEvent(Event e);
    void displayRawStream();

    // L2: Store verified event (noise-removed) — O(1)
    void storeVerifiedEvent(Event e);
    void displayVerifiedStream();

    // L3: Store anomaly event — O(1)
    void storeAnomalyEvent(Event e);
    void displayAnomalyStream();

    // DOUBLY LINKED LIST OPERATIONS (L4-L6)

    // L4: Forward Correction — fix future events when past is corrected
    void addForwardCorrectionEvent(Event e);
    void traverseForward();      // Menu 3.2
    void applyForwardCorrection(int timestamp, double newValue);

    // L5: Backward Correction — go back and fix old events
    void addBackwardCorrectionEvent(Event e);
    void traverseBackward();     // Menu 3.3
    void applyBackwardCorrection(int timestamp, double newValue);

    // L6: State Synchronization — ensure consistency
    void addSyncEvent(Event e);
    void synchronizeAllStates();

    // CIRCULAR LINKED LIST OPERATIONS (L7-L10)

    // L7: Local Monitoring — monitor single zone repeatedly
    void addToLocalLoop(Event e);
    void runLocalMonitoring(int cycles);  // Menu 3.4

    // L8: System-Wide Monitoring — scan all zones
    void addToSystemLoop(Event e);
    void runSystemWideMonitoring(int cycles);

    // L9: Emergency Monitoring — activated on danger
    void addToEmergencyLoop(Event e);
    void runEmergencyMonitoring(int cycles);

    // L10: Stability Monitoring — long-term checks
    void addToStabilityLoop(Event e);
    void runStabilityMonitoring(int cycles);

    // GENERAL OPERATIONS

    // Store event (dispatches to raw, then checks for verified/anomaly)
    void storeEvent(Event e);

    // Restore last stable state — Menu 3.5
    Event getLastStableEvent();

    // Get total event counts
    int getRawCount()      { return rawCount; }
    int getVerifiedCount() { return verifiedCount; }
    int getAnomalyCount()  { return anomalyCount; }

private:
    // Internal helpers
    void insertSingly(SinglyNode*& head, Event e, int& count);
    void displaySingly(SinglyNode* head, const char* label);
    void insertDoubly(DoublyNode*& head, DoublyNode*& tail, Event e);
    void insertCircular(CircularNode*& head, Event e, int& size);
    void runCircularLoop(CircularNode* head, int size, int cycles, const char* label);

    // Noise check helper
    bool isNoisy(Event current, Event previous);
    bool isAnomaly(Event e);
};

#endif // EVENT_MEMORY_H
