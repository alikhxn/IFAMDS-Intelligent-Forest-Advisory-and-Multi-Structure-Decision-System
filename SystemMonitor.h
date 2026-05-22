/*
IFAMDS — Department 8: System Monitoring
File   : SystemMonitor.h
Purpose: Tracks execution latency, subsystem load,
bottleneck detection, and overall system health.

Time Complexities: All O(1) per metric update.
*/

#ifndef SYSTEM_MONITOR_H
#define SYSTEM_MONITOR_H

#include "../core/types.h"

const int MAX_MODULES = 8;  // 8 departments

struct ModuleMetrics {
    char   name[30];
    int    activeTasks;
    int    capacity;
    double latency;       // ms simulated
    double load;          // activeTasks / capacity
    bool   isBottleneck;

    ModuleMetrics() : activeTasks(0), capacity(100), latency(0),
                      load(0), isBottleneck(false) {
        strcpy(name, "Unknown");
    }
};

class SystemMonitor {
private:
    ModuleMetrics modules[MAX_MODULES];
    double overallLatency;
    double overallLoad;
    bool   systemHealthy;
    int    warningCount;
    int    emergencyCount;

public:
    SystemMonitor();

    // Initialize module names
    void initializeModules();

    // Update module metrics
    void updateModuleLoad(int moduleId, int tasks, double latency);

    // Monitor system load (Menu 9.1)
    void monitorSystemLoad();

    // Track execution time (Menu 9.2)
    void trackExecutionTime(const char* operation, double timeMs);

    // Detect bottlenecks (Menu 9.3)
    void detectBottlenecks();

    // Optimize performance (Menu 9.4)
    void optimizePerformance();

    // View system health (Menu 9.5)
    void viewSystemHealth();

    // Get overall status
    bool isSystemHealthy() { return systemHealthy; }
};

#endif
