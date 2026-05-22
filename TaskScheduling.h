/*

IFAMDS — Department 4: Task Scheduling & Priority Engine
File   : TaskScheduling.h
Purpose: Queue-based scheduling with 4 queue instances:
Q1: Routine Monitoring (FIFO)
Q2: Continuous Surveillance (FIFO)
Q3: Emergency Response (Priority Queue)
Q4: Multi-Factor Decision (FIFO)

Time Complexities:
Enqueue (FIFO):        O(1)
Dequeue (FIFO):        O(1) / O(n) for shifting
Enqueue (Priority):    O(n) — insertion sort style
Dequeue (Priority):    O(1)
Priority switch:       O(n)

 */

#ifndef TASK_SCHEDULING_H
#define TASK_SCHEDULING_H

#include "../core/types.h"

class TaskScheduling {
private:
    //Q1: Routine Monitoring Queue (FIFO)
    Task routineQueue[MAX_QUEUE_SIZE];
    int routineFront, routineRear, routineCount;

    //Q2: Continuous Surveillance Queue (FIFO)
    Task surveillanceQueue[MAX_QUEUE_SIZE];
    int survFront, survRear, survCount;

    //Q3: Emergency Response Queue (Priority-based)
    Task emergencyQueue[MAX_QUEUE_SIZE];
    int emergencyCount;

    //Q4: Multi-Factor Decision Queue (FIFO)
    Task multiFactorQueue[MAX_QUEUE_SIZE];
    int multiFront, multiRear, multiCount;

    int nextTaskId;

public:
    TaskScheduling();

    // Q1: Routine Monitoring Queue

    // Enqueue normal task — O(1)
    void addRoutineTask(int zoneId, const char* desc);

    // Dequeue from routine queue — O(1) amortized
    Task processRoutineTask();

    // Display routine queue contents
    void displayRoutineQueue();

    // Q2: Surveillance Queue

    // Enqueue surveillance task — O(1)
    void addSurveillanceTask(int zoneId, const char* desc);

    // Dequeue from surveillance queue — O(1) amortized
    Task processSurveillanceTask();

    // Display surveillance queue
    void displaySurveillanceQueue();

    // Q3: Emergency Queue (Priority)

    // Enqueue with priority — O(n) sorted insertion
    void addEmergencyTask(int zoneId, Priority p, const char* desc);

    // Dequeue highest priority — O(1)
    Task processEmergencyTask();

    // Display emergency queue
    void displayEmergencyQueue();

    // Q4: Multi-Factor Decision Queue

    // Enqueue multi-factor task — O(1)
    void addMultiFactorTask(int zoneId, const char* desc);

    // Dequeue from multi-factor queue — O(1) amortized
    Task processMultiFactorTask();

    // Display multi-factor queue
    void displayMultiFactorQueue();

    // GENERAL OPERATIONS

    // Process next task (picks from highest priority queue first)
    Task processNextTask();

    // Priority switching — move task from routine to emergency
    void escalateToEmergency(int zoneId);

    // Load balancing — redistribute if one queue is too full
    void balanceLoad();

    // Pause and resume
    void pauseProcessing();
    void resumeProcessing();

    // Display all queues summary
    void displayAllQueues();

    // Get counts
    int getRoutineCount()      { return routineCount; }
    int getSurveillanceCount() { return survCount; }
    int getEmergencyCount()    { return emergencyCount; }
    int getMultiFactorCount()  { return multiCount; }
    int getTotalTasks();
};

#endif // TASK_SCHEDULING_H
