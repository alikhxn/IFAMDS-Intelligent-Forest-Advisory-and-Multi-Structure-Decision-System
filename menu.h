/*
IFAMDS — Menu System
File   : menu.h
Purpose: Main menu-driven interface covering all 10 sections.
 */

#ifndef MENU_H
#define MENU_H

#include "../core/types.h"
#include "../D1_EnvData/EnvAcquisition.h"
#include "../D2_EventMemory/EventMemory.h"
#include "../D3_ExecutionControl/ExecControl.h"
#include "../D4_TaskScheduling/TaskScheduling.h"
#include "../D5_Decision/DecisionTree.h"
#include "../D6_Routing/SpatialRouting.h"
#include "../D7_Indexing/HashIndexing.h"
#include "../D8_Monitoring/SystemMonitor.h"

class Menu {
private:
    EnvAcquisition envData;
    EventMemory eventMem;
    ExecControl execCtrl;
    TaskScheduling taskSched;
    DecisionTree decTree;
    SpatialRouting routing;
    HashIndexing hashIdx;
    SystemMonitor monitor;

    int simTime;  // Simulated timestamp

public:
    Menu();

    // Initialize all subsystems
    void initializeSystem();

    // Main loop
    void run();

    // 10 Sub-Menus
    void menuInputData();              // 1
    void menuViewForestGrid();         // 2
    void menuEventMemory();            // 3
    void menuFireDetection();          // 4
    void menuTaskScheduling();         // 5
    void menuDecisionSystem();         // 6
    void menuSpatialRouting();         // 7
    void menuHashAccess();             // 8
    void menuSystemMonitoring();       // 9
    void menuScenarioSimulation();     // 10

    // Scenario functions
    void scenarioCascadingFire();      // 10.1
    void scenarioSensorFailure();      // 10.2
    void scenarioMultiFactorAnomaly(); // 10.3
    void scenarioSystemOverload();     // 10.4
    void scenarioGlobalEmergency();    // 10.5
    void runFullSimulation();          // 10.6
};

#endif
