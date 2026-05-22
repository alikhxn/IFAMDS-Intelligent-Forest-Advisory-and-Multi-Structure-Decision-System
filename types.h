/*
  IFAMDS - Intelligent Forest Advisory and Multi-Structure Decision System
    File   : types.h
Purpose: Global constants, structs, and data types used across ALL departments (D1-D8).

 */

#ifndef TYPES_H
#define TYPES_H

#include <iostream>
#include <cstring>
#include <cmath>
#include <ctime>
#include <cstdlib>

using namespace std;

//  GLOBAL CONSTANTS 

const int MAX_ZONES = 10;   // Total forest zones
const int GRID_ROWS = 5;    // Forest grid rows
const int GRID_COLS = 5;    // Forest grid columns
const int MAX_EVENTS = 200;  // Max events in memory
const int MAX_QUEUE_SIZE = 100;  // Max queue capacity
const int HASH_TABLE_SIZE = 23;   // Prime number for hashing
const int MAX_TREE_NODES = 50;   // Max nodes per tree
const int MAX_TIME_SERIES = 50;   // Max time-series readings
const int MAX_SENSORS = 20;   // Max sensor count

//  THRESHOLD CONSTANTS 
// These are the "safe limits" as per the project

const double TEMP_THRESHOLD = 45.0;  // Celsius - above this = fire risk
const double HUMIDITY_LOW = 20.0;  // Percent  - below this = dry condition
const double SMOKE_THRESHOLD = 70.0;  // Level    - above this = possible fire
const double NOISE_DELTA = 15.0;  // Max allowed change between consecutive readings
const double ANOMALY_THETA = 25.0;  // Deviation from normal to flag anomaly
const double FIRE_SPREAD_RATE = 0.5;   // Above this = escalate alert
const double RISK_THRESHOLD = 0.6;   // Above this = activate response

//  ENUMS 

enum Priority {
    LOW = 0,
    NORMAL = 1,
    HIGH = 2,
    CRITICAL = 3
};

enum AlertLevel {
    SAFE = 0,
    CAUTION = 1,
    WARNING = 2,
    DANGER = 3,
    EMERGENCY = 4
};

enum EventType {
    RAW_EVENT = 0,
    VERIFIED_EVENT = 1,
    ANOMALY_EVENT = 2,
    CORRECTED_EVENT = 3
};

enum TaskType {
    ROUTINE_TASK = 0,
    SURVEILLANCE_TASK = 1,
    EMERGENCY_TASK = 2,
    MULTI_FACTOR_TASK = 3
};

//  CORE STRUCTS 

// Represents a single sensor reading from the forest
struct SensorData {
    int zoneId;
    double temperature;
    double humidity;
    double smokeLevel;
    double windSpeed;
    int timestamp;    // Simulated time step

    SensorData() : zoneId(0), temperature(0), humidity(0), smokeLevel(0), windSpeed(0), timestamp(0) {}
};

// Represents a forest zone
struct Zone {
    int id;
    char name[50];
    double terrainSlope;
    double dryness;
    double vegetationDensity;
    double riskScore;
    AlertLevel alertLevel;

    Zone() : id(0), terrainSlope(0), dryness(0), vegetationDensity(0), riskScore(0), alertLevel(SAFE) {
        strcpy(name, "Unknown");
    }
};

// Represents a time-stamped event used by linked lists (D2)
struct Event {
    double value;
    int timestamp;
    int zoneId;
    EventType type;

    Event() : value(0), timestamp(0), zoneId(0), type(RAW_EVENT) {}
    Event(double v, int t, int z, EventType et)
        : value(v), timestamp(t), zoneId(z), type(et) {}
};

// Represents a system task used by queues (D4)
struct Task {
    int taskId;
    TaskType type;
    Priority priority;
    int zoneId;
    char description[100];
    int timestamp;

    Task() : taskId(0), type(ROUTINE_TASK), priority(NORMAL), zoneId(0), timestamp(0) {
        strcpy(description, "No description");
    }
};

// Represents a resource item used by trees (D5)
struct Resource {
    int id;
    char name[50];
    double available;
    double required;
    int assignedZone;

    Resource() : id(0), available(0), required(0), assignedZone(-1) {
        strcpy(name, "Unnamed");
    }
};

// Represents a hash table entry used by indexing (D7)
struct HashEntry {
    int key;             // Zone ID
    double temperature;
    double smokeLevel;
    double humidity;
    bool occupied;
    int accessCount;     // For cache tracking

    HashEntry() : key(-1), temperature(0), smokeLevel(0), humidity(0), occupied(false), accessCount(0) {}
};

// Represents system performance metrics used by monitoring (D8)
struct SystemMetrics {
    double executionLatency;
    int activeTasks;
    int processingCapacity;
    double systemLoad;
    bool bottleneckDetected;
    char bottleneckModule[50];

    SystemMetrics() : executionLatency(0), activeTasks(0), processingCapacity(MAX_QUEUE_SIZE), systemLoad(0), bottleneckDetected(false) {
        strcpy(bottleneckModule, "None");
    }
};

//  UTILITY FUNCTIONS 

// Simple utility to print a separator line
inline void printSeparator() {
    cout<<"============================================================"<<endl;
}

// Print a section header
inline void printHeader(const char* title) {
    cout<<endl;
    printSeparator();
    cout<<"  "<<title<<endl;
    printSeparator();
}

// Get string representation of Priority
inline const char* priorityToString(Priority p) {
    switch (p) {
        case LOW:      return "LOW";
        case NORMAL:   return "NORMAL";
        case HIGH:     return "HIGH";
        case CRITICAL: return "CRITICAL";
        default:       return "UNKNOWN";
    }
}

// Get string representation of AlertLevel
inline const char* alertToString(AlertLevel a) {
    switch (a) {
        case SAFE: return "SAFE";
        case CAUTION: return "CAUTION";
        case WARNING: return "WARNING";
        case DANGER: return "DANGER";
        case EMERGENCY: return "EMERGENCY";
        default: return "UNKNOWN";
    }
}

#endif // TYPES_H
