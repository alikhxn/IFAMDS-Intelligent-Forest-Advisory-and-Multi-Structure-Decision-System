/*
IFAMDS — Department 3: Execution Control & Reasoning
File: ExecControl.h
Purpose: Stack-based state tracking, checkpointing,
and rollback capability. Uses a manual stack
(array-based) to store system snapshots.

Time Complexities:
Push checkpoint: O(1)
Pop (rollback):  O(1)
Peek:            O(1)
*/

#ifndef EXEC_CONTROL_H
#define EXEC_CONTROL_H

#include "../core/types.h"

const int MAX_CHECKPOINTS = 50;
const int MAX_EXEC_STEPS  = 100;

// A snapshot of the system state at a given moment
struct SystemState {
    int timestamp;
    double zoneTemps[MAX_ZONES];
    double zoneSmoke[MAX_ZONES];
    double zoneHumidity[MAX_ZONES];
    AlertLevel zoneAlerts[MAX_ZONES];
    bool isValid;
    char description[100];

    SystemState() : timestamp(0), isValid(false) {
        for (int i = 0; i < MAX_ZONES; i++) {
            zoneTemps[i] = 0;
            zoneSmoke[i] = 0;
            zoneHumidity[i] = 0;
            zoneAlerts[i] = SAFE;
        }
        strcpy(description, "Empty state");
    }
};

// An execution step record
struct ExecStep {
    int stepId;
    char operation[100];
    bool successful;
    double resultValue;
    int timestamp;

    ExecStep() : stepId(0), successful(true), resultValue(0), timestamp(0) {
        strcpy(operation, "No operation");
    }
};

class ExecControl {
private:
    // Stack for system state checkpoints (array-based stack)
    SystemState checkpointStack[MAX_CHECKPOINTS];
    int stackTop;

    // Execution history log
    ExecStep executionLog[MAX_EXEC_STEPS];
    int logCount;

    // Current active state
    SystemState currentState;
    int currentTimestamp;

public:
    ExecControl();

    //STACK OPERATIONS (Checkpointing)

    // Push a checkpoint onto the stack — O(1)
    void saveCheckpoint(const char* desc);

    // Pop and restore the most recent checkpoint — O(1)
    bool rollback();

    // Peek at the top checkpoint without removing — O(1)
    SystemState peekCheckpoint();

    // Check if stack is empty
    bool isStackEmpty();

    // Check if stack is full
    bool isStackFull();

    // Display all stored checkpoints
    void displayCheckpoints();

    //STATE MANAGEMENT

    // Update current system state with zone data
    void updateZoneState(int zoneId, double temp, double smoke, double humidity, AlertLevel alert);

    // Get current state
    SystemState getCurrentState();

    // Validate current state consistency
    bool validateCurrentState();

    //EXECUTION LOGGING

    // Log an execution step
    void logStep(const char* operation, bool success, double result);

    // Display execution history
    void displayExecutionLog();

    // Get the number of steps logged
    int getLogCount() { return logCount; }

    //INCONSISTENCY DETECTION

    // Check if current state has logical mismatches
    bool detectInconsistency();

    // Attempt automatic recovery
    void attemptRecovery();
};

#endif // EXEC_CONTROL_H
