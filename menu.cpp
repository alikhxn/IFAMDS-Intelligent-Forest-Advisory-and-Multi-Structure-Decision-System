/*
Is file mein saray menus hain jo command line pe nazar atay hain.
User inputs ko validate karna, ghalat input ko identify karna aur phir
user ki choice ke hisab se sahi functions ko call karna
 */

#include "menu.h"

// input range may check karne wala func
static int readIntRange(int minVal, int maxVal, const char* prompt) {
    for(;;) { 
        char buffer[100];
        cout<<prompt; 
        cin>>buffer;
        
        bool hasDecimal = false;
        bool invalid = false;
        
        int i = 0;
        // string me check karo number hi h na
        while (buffer[i] != '\0') {
            if (buffer[i] == '.') { 
                hasDecimal = true; 
                break; 
            }
            if ((buffer[i] < '0' || buffer[i] > '9') && buffer[i] != '-') { 
                invalid = true; 
                break; 
            }
            i++;
        }
        
        if (hasDecimal) {
            // no decimal
            cout<<"  Invalid input. Decimals not allowed. Please enter a whole number ("<<minVal<<"-"<<maxVal<<")."<<endl;
            cin.clear(); cin.ignore(1000, '\n'); 
            continue;
        }
        if (invalid) {
            //no alphabet
            cout<<"  Invalid input. Please enter a number ("<<minVal<<"-"<<maxVal<<")."<<endl;
            cin.clear(); cin.ignore(1000, '\n'); 
            continue;
        }
        
        // manual parsing string to int
        int val = 0;
        i = 0;  // reuse existing i variable
        bool isNegative = false;
        if (buffer[0] == '-') {
            isNegative = true;
            i = 1;
        }
        for (; buffer[i] != '\0'; i++) {
            val = val * 10 + (buffer[i] - '0');
        }
        if (isNegative) val = -val;
        
        cin.ignore(1000, '\n');
        
        // sab theek laga tou check karo range
        if (val >= minVal && val <= maxVal) {
            return val;
        }
        cout<<"  Value must be between "<<minVal<<" and "<<maxVal<<". Try again."<<endl;
    }
}

// zone ID lene ke lie
static int readZoneId() {
    for(;;) {
        char buffer[100];
        cout<<"  Zone ID (0-"<<MAX_ZONES - 1<<"): ";
        cin>>buffer;
        
        bool hasDecimal = false;
        bool hasAlpha = false;
        
        int i = 0;
        while (buffer[i] != '\0') {
            if (buffer[i] == '.') { 
                hasDecimal = true; 
                break; 
            }
            if ((buffer[i] < '0' || buffer[i] > '9') && buffer[i] != '-') { 
                hasAlpha = true; 
                break; 
            }
            i++;
        }
        
        if (hasDecimal) {
            cout<<"  Invalid zone ID. Please enter a whole number (no decimals): ";
            cin.clear(); cin.ignore(1000, '\n'); 
            continue;
        }
        if (hasAlpha) {
            cout<<"  Invalid zone ID. Please enter a number: ";
            cin.clear(); cin.ignore(1000, '\n'); 
            continue;
        }
        
        // manual parsing string to int
        int z = 0;
        i = 0;  // reuse existing i variable
        bool isNegative = false;
        if (buffer[0] == '-') {
            isNegative = true;
            i = 1;
        }
        for (; buffer[i] != '\0'; i++) {
            z = z * 10 + (buffer[i] - '0');
        }
        if (isNegative) z = -z;
        
        if (z < 0 || z >= MAX_ZONES) {
            cout<<"  Zone ID must be between 0 and "<<MAX_ZONES - 1<<". Try again."<<endl;
            cin.clear(); cin.ignore(1000, '\n'); 
            continue;
        }
        cin.ignore(1000, '\n');
        return z; 
        // returning zone ID
    }
}

// point wali values lenay ke lie
static double readDoubleRange(double minVal, double maxVal, const char* prompt) {
    double val;
    for(;;) {
        cout<<prompt;
        // check jab tak sai value miljaye
        for(; !(cin>>val); ) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout<<"  Invalid input. Please enter a number: ";
        }
        if (val >= minVal && val <= maxVal) { 
            cin.ignore(1000, '\n'); 
            return val; 
        }
        cout<<"  Value must be between "<<minVal<<" and "<<maxVal<<". Try again."<<endl;
        cin.ignore(1000, '\n');
    }
}

// string lene k liye
static void readDescription(char* desc, int size) {
    for(;;) {
        cin.ignore(1000, '\n');
        cin.getline(desc, size);
        bool empty = true;
        
        int i = 0;
        // check karo kya string khali hai
        while (i < size && desc[i] != '\0') {
            if (desc[i] != ' ' && desc[i] != '\t') { 
                empty = false; 
                break; 
            }
            i++;
        }
        if (!empty) {
            return; // if valid string then return
        }
        cout<<"  Description cannot be empty. Please enter a description: ";
    }
}

// constructor
Menu::Menu() { 
    simTime = 0; 
}

// starting all systems
void Menu::initializeSystem() {
    cout<<"\n  IFAMDS - System Initialization"<<endl;
    cout<<"  Initializing all 8 departments"<<endl;
    
    // sab module start kr die
    envData.initializeBaseline();
    envData.initializeForestGrid();
    routing.loadForestGraph();
    decTree.initializeAllTrees();
    monitor.initializeModules();
    
    cout<<"\n   All systems ready - Forest Advisory is live"<<endl;
}

// menu shuru
void Menu::run() {
    initializeSystem(); 
    int choice = -1;

    for(; choice != 0; ) {
        cout<<"\n  IFAMDS - MAIN MENU"<<endl;
        cout<<" 1. Input Environmental Data"<<endl;
        cout<<" 2. View Forest Grid Status"<<endl;
        cout<<" 3. Event Memory System"<<endl;
        cout<<" 4. Fire Detection and Control"<<endl;
        cout<<" 5. Task Scheduling System"<<endl;
        cout<<" 6. Decision System"<<endl;
        cout<<" 7. Spatial Routing System"<<endl;
        cout<<" 8. Hash-Based Fast Access System"<<endl;
        cout<<" 9. System Monitoring"<<endl;
        cout<<" 10. Scenario Simulation"<<endl;
        cout<<" 0. Exit System"<<endl;
        
        choice = readIntRange(0, 10, "  Enter choice: "); 

        // menu ke different options ke liye
        switch (choice) {
            case 1: menuInputData(); break;
            case 2: menuViewForestGrid(); break;
            case 3: menuEventMemory(); break;
            case 4: menuFireDetection(); break;
            case 5: menuTaskScheduling(); break;
            case 6: menuDecisionSystem(); break;
            case 7: menuSpatialRouting(); break;
            case 8: menuHashAccess(); break;
            case 9: menuSystemMonitoring(); break;
            case 10: menuScenarioSimulation(); break;
            case 0: cout<<"\n  Exiting IFAMDS.\n"; break;
            default: cout<<"  Invalid choice. Try again."<<endl;
        }
    }
}

// option 1
void Menu::menuInputData() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  1. Input Environmental Data"<<endl;
        cout<<" 1.1 Add Sensor Reading"<<endl;
        cout<<" 1.2 Store Data in Dynamic Array"<<endl;
        cout<<" 1.3 Compare with Static Baseline"<<endl;
        cout<<" 1.4 Validate and Filter Noise"<<endl;
        cout<<" 0. Back to Main Menu"<<endl;
        
        sub = readIntRange(0, 4, "  Choice: ");

        if (sub == 1) {
            // naya data agya
            int z = readZoneId();
            double t = readDoubleRange(-50.0, 150.0, "  Temperature (C, -50 to 150): ");
            double h = readDoubleRange(0.0, 100.0, "  Humidity (%, 0 to 100): ");
            double s = readDoubleRange(0.0, 100.0, "  Smoke Level (0 to 100): ");
            cout<<endl;
            
            envData.ingestSensorData(z, t, h, s);
            hashIdx.insertData(z, t, s, h);
            
            Event e(t, simTime++, z, RAW_EVENT);
            eventMem.storeEvent(e);
            
            // khatra hai ya nai checking according to the threshold
            AlertLevel al;
            if (t > TEMP_THRESHOLD) {
                al = DANGER;
            } else {
                al = SAFE;
            }
            execCtrl.updateZoneState(z, t, s, h, al);
            
            execCtrl.saveCheckpoint("After sensor reading");
            monitor.updateModuleLoad(0, envData.getReadingCount(z), 1.5);
            
        } else if (sub == 2) {
            // saving data in dynamic array
            int z = readZoneId();
            double t = readDoubleRange(-50.0, 150.0, "  Temperature (C, -50 to 150): ");
            double h = readDoubleRange(0.0, 100.0, "  Humidity (%, 0 to 100): ");
            double s = readDoubleRange(0.0, 100.0, "  Smoke (0 to 100): ");
            cout<<endl;
            envData.ingestSensorData(z, t, h, s);
            
        } else if (sub == 3) {
            // baseline ke sath comparison
            int z = readZoneId();
            cout<<endl;
            envData.compareWithBaseline(z);
            
        } else if (sub == 4) {
            // noise filter
            int z = readZoneId();
            cout<<endl;
            envData.validateAndFilterNoise(z);
        }
        cout<<endl;
    }
}

// option 2
void Menu::menuViewForestGrid() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  2. View Forest Grid Status"<<endl;
        cout<<" 2.1 Display 1D Time Series Data"<<endl;
        cout<<" 2.2 Display 2D Forest Zone Matrix"<<endl;
        cout<<" 2.3 View Zone-wise Conditions"<<endl;
        cout<<" 0.  Back"<<endl;
        
        sub = readIntRange(0, 3, "  Choice: ");

        if (sub == 1) {
            int z = readZoneId();
            cout<<endl;
            envData.display1DTimeSeries(z);
        } else if (sub == 2) {
            envData.display2DForestGrid();
        } else if (sub == 3) {
            int z = readZoneId();
            cout<<endl;
            envData.displayZoneConditions(z);
        }
        cout<<endl;
    }
}

// option 3
void Menu::menuEventMemory() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  3. Event Memory System"<<endl;
        cout<<" 3.1 Store Event (Linked List)"<<endl;
        cout<<" 3.2 Traverse Event History Forward"<<endl;
        cout<<" 3.3 Traverse Event History Backward"<<endl;
        cout<<" 3.4 Circular Event Monitoring"<<endl;
        cout<<" 3.5 Restore Last Stable State"<<endl;
        cout<<" 0.  Back"<<endl;
        
        sub = readIntRange(0, 5, "  Choice: ");

        if (sub == 1) {
            int z = readZoneId();
            double v = readDoubleRange(-1000.0, 1000.0, "  Value: ");
            cout<<endl;
            Event e(v, simTime++, z, RAW_EVENT);
            eventMem.storeEvent(e);
        } else if (sub == 2) {
            eventMem.traverseForward();
        } else if (sub == 3) {
            eventMem.traverseBackward();
        } else if (sub == 4) {
            int cycles = readIntRange(1, 100, "  Number of monitoring cycles (1-100): ");
            cout<<endl;
            eventMem.runLocalMonitoring(cycles);
        } else if (sub == 5) {
            eventMem.getLastStableEvent();
        }
        cout<<endl;
    }
}

// option 4
void Menu::menuFireDetection() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  4. Fire Detection and Control"<<endl;
        cout<<" 4.1 Detect Fire Risk (Threshold Check)"<<endl;
        cout<<" 4.2 Trigger Emergency Alert"<<endl;
        cout<<" 4.3 Priority-Based Fire Response"<<endl;
        cout<<" 4.4 Simulate Fire Spread (Graph BFS)"<<endl;
        cout<<" 4.5 Allocate Firefighting Resources"<<endl;
        cout<<" 0.  Back"<<endl;
        
        sub = readIntRange(0, 5, "  Choice: ");

        if (sub == 1) {
            int z = readZoneId();
            cout<<endl;
            envData.filterAnomalies(z); // check for fire
        } else if (sub == 2) {
            int z = readZoneId();
            cout<<endl;
            double temp = envData.getCurrentTemp(z);
            double smoke = envData.getCurrentSmoke(z);
            double risk = decTree.computeRiskScore(decTree.classifyFireLevel(temp, smoke), smoke, temp);
            
            if (risk > RISK_THRESHOLD) {
                // trigger alert
                taskSched.addEmergencyTask(z, CRITICAL, "FIRE ALERT!");
                execCtrl.saveCheckpoint("Before fire response");
            }
        } else if (sub == 3) {
            taskSched.displayEmergencyQueue();
            taskSched.processEmergencyTask();
        } else if (sub == 4) {
            int z = readZoneId();
            int steps = readIntRange(1, 50, "  Spread Steps (1-50): ");
            cout<<endl;
            routing.simulateFireSpread(z, steps);
        } else if (sub == 5) {
            int z = readZoneId();
            cout<<endl;
            decTree.allocateFirefightingResources(z);
        }
        cout<<endl;
    }
}

// option 5
void Menu::menuTaskScheduling() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  5. Task Scheduling System"<<endl;
        cout<<" 5.1 Add Routine Task (Queue)"<<endl;
        cout<<" 5.2 Add Surveillance Task"<<endl;
        cout<<" 5.3 Add Emergency Task (Priority Queue)"<<endl;
        cout<<" 5.4 Process Tasks (FIFO / Priority)"<<endl;
        cout<<" 5.5 Pause and Resume Tasks"<<endl;
        cout<<" 0.  Back"<<endl;
        
        sub = readIntRange(0, 5, "  Choice: ");

        if (sub == 1) {
            int z = readZoneId();
            char desc[100];
            cout<<"  Description: ";
            readDescription(desc, 100);
            cout<<endl;
            taskSched.addRoutineTask(z, desc);
        } else if (sub == 2) {
            int z = readZoneId();
            char desc[100];
            cout<<"  Description: ";
            readDescription(desc, 100);
            cout<<endl;
            taskSched.addSurveillanceTask(z, desc);
        } else if (sub == 3) {
            int z = readZoneId();
            int p = readIntRange(0, 3, "  Priority (0=LOW,1=NORMAL,2=HIGH,3=CRITICAL): ");
            char desc[100];
            cout<<"  Description: ";
            readDescription(desc, 100);
            cout<<endl;
            taskSched.addEmergencyTask(z, (Priority)p, desc);
        } else if (sub == 4) {
            taskSched.processNextTask();
        } else if (sub == 5) {
            taskSched.pauseProcessing();
            cout<<"  Press any key to resume..."; cin.ignore(); cin.get();
            taskSched.resumeProcessing();
        }
        cout<<endl;
    }
}

// option 6
void Menu::menuDecisionSystem() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  6. Decision System"<<endl;
        cout<<" 6.1 Compute Risk Score"<<endl;
        cout<<" 6.2 Zone-Level Decision Tree"<<endl;
        cout<<" 6.3 Regional Decision Processing"<<endl;
        cout<<" 6.4 Global Emergency Decision"<<endl;
        cout<<" 6.5 Execute Final Action"<<endl;
        cout<<" 0.  Back"<<endl;
        
        sub = readIntRange(0, 5, "  Choice: ");

        if (sub == 1) {
            double fire = readDoubleRange(0.0, 1.0, "  Fire intensity (0-1): ");
            double smoke = readDoubleRange(0.0, 100.0, "  Smoke level (0-100): ");
            double temp = readDoubleRange(-50.0, 150.0, "  Temperature (-50 to 150): ");
            cout<<endl;
            decTree.computeRiskScore(fire, smoke, temp);
        } else if (sub == 2) {
            int z = readZoneId();
            double risk = readDoubleRange(0.0, 1.0, "  Risk Score (0-1): ");
            cout<<endl;
            decTree.makeZoneLevelDecision(z, risk);
        } else if (sub == 3) {
            double risks[MAX_ZONES];
            cout<<"  Enter risk scores for all zones:"<<endl;
            
            int i = 0;
            while (i < MAX_ZONES) {
                // array bnana for prompt
                char prompt[60];
                strcpy(prompt, "    Zone ");
                char numBuf[12];
                int n = i, len = 0;
                
                if (n == 0) { 
                    numBuf[0] = '0'; 
                    len = 1; 
                } else { 
                    while (n > 0) { 
                        numBuf[len++] = '0' + n % 10; 
                        n /= 10; 
                    } 
                }
                
                int j = 0;
                while (j < len / 2) { 
                    char t = numBuf[j]; 
                    numBuf[j] = numBuf[len - 1 - j]; 
                    numBuf[len - 1 - j] = t; 
                    j++;
                }
                numBuf[len] = '\0';
                
                strcat(prompt, numBuf);
                strcat(prompt, " (0-1): ");
                risks[i] = readDoubleRange(0.0, 1.0, prompt); // input lie jao
                i++;
            }
            decTree.processRegionalDecision(risks, MAX_ZONES);
        } else if (sub == 4) {
            double risks[MAX_ZONES];
            int i = 0;
            while (i < MAX_ZONES) {
                risks[i] = envData.getCurrentTemp(i) / 100.0;
                i++;
            }
            decTree.triggerGlobalEmergency(risks, MAX_ZONES);
        } else if (sub == 5) {
            int z = readZoneId();
            double risk = readDoubleRange(0.0, 1.0, "  Risk Score (0-1): ");
            cout<<endl;
            decTree.executeFinalAction(z, risk);
        }
        cout<<endl;
    }
}

// option 7
void Menu::menuSpatialRouting() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  7. Spatial Routing System"<<endl;
        cout<<" 7.1 Load Graph (Adjacency List)"<<endl;
        cout<<" 7.2 Load Graph (Adjacency Matrix)"<<endl;
        cout<<" 7.3 BFS Traversal (Fire Spread)"<<endl;
        cout<<" 7.4 DFS Traversal (Deep Analysis)"<<endl;
        cout<<" 7.5 Compute Safe Path"<<endl;
        cout<<" 7.6 Update Blocked Routes"<<endl;
        cout<<" 0.  Back"<<endl;
        
        sub = readIntRange(0, 6, "  Choice: ");

        if (sub == 1) {
            routing.displayAdjacencyList();
        } else if (sub == 2) {
            routing.displayAdjacencyMatrix();
        } else if (sub == 3) {
            int z = readZoneId();
            cout<<endl;
            routing.BFS(z);
        } else if (sub == 4) {
            int z = readZoneId();
            cout<<endl;
            routing.DFS(z);
        } else if (sub == 5) {
            int s = readZoneId();
            int d = readZoneId();
            cout<<endl;
            routing.computeSafePath(s, d);
        } else if (sub == 6) {
            int s = readZoneId();
            int d = readZoneId();
            cout<<endl;
            routing.blockRoute(s, d);
        }
        cout<<endl;
    }
}

// option 8
void Menu::menuHashAccess() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  8. Hash-Based Fast Access System"<<endl;
        cout<<" 8.1 Insert Data (Hash Table)"<<endl;
        cout<<" 8.2 Retrieve Data (O(1) Access)"<<endl;
        cout<<" 8.3 Handle Collisions"<<endl;
        cout<<" 8.4 Update Cache"<<endl;
        cout<<" 8.5 View Index Table"<<endl;
        cout<<" 0.  Back"<<endl;
        
        sub = readIntRange(0, 5, "  Choice: ");

        if (sub == 1) {
            int z = readZoneId();
            double t = readDoubleRange(-50.0, 150.0, "  Temperature (-50 to 150): ");
            double s = readDoubleRange(0.0, 100.0, "  Smoke (0 to 100): ");
            double h = readDoubleRange(0.0, 100.0, "  Humidity (%, 0 to 100): ");
            cout<<endl;
            hashIdx.insertData(z, t, s, h);
        } else if (sub == 2) {
            int z = readZoneId();
            cout<<endl;
            hashIdx.retrieveData(z);
        } else if (sub == 3) {
            hashIdx.displayCollisionChains();
        } else if (sub == 4) {
            hashIdx.displayCache();
        } else if (sub == 5) {
            hashIdx.displayFullTable();
        }
        cout<<endl;
    }
}

// option 9
void Menu::menuSystemMonitoring() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  9. System Monitoring"<<endl;
        cout<<" 9.1 Monitor System Load"<<endl;
        cout<<" 9.2 Track Execution Time"<<endl;
        cout<<" 9.3 Detect Bottlenecks"<<endl;
        cout<<" 9.4 Optimize Performance"<<endl;
        cout<<" 9.5 View System Health"<<endl;
        cout<<" 0.  Back"<<endl;
        
        sub = readIntRange(0, 5, "  Choice: ");

        if (sub == 1) monitor.monitorSystemLoad();
        else if (sub == 2) {
            monitor.trackExecutionTime("Manual check", 2.5);
        } else if (sub == 3) monitor.detectBottlenecks();
        else if (sub == 4) monitor.optimizePerformance();
        else if (sub == 5) monitor.viewSystemHealth();
        cout<<endl;
    }
}

// option 10 scenarios k lie
void Menu::menuScenarioSimulation() {
    int sub = -1;
    for(; sub != 0; ) {
        cout<<"\n  10. Scenario Simulation"<<endl;
        cout<<" 10.1 Cascading Fire Scenario"<<endl;
        cout<<" 10.2 Sensor Failure Scenario"<<endl;
        cout<<" 10.3 Multi-Factor Anomaly Scenario"<<endl;
        cout<<" 10.4 System Overload Scenario"<<endl;
        cout<<" 10.5 Global Emergency Scenario"<<endl;
        cout<<" 10.6 Run Full System Simulation"<<endl;
        cout<<"  0.   Back"<<endl;
        
        sub = readIntRange(0, 6, "  Choice: ");

        // switch for the menu
        switch (sub) {
            case 1: scenarioCascadingFire(); break;
            case 2: scenarioSensorFailure(); break;
            case 3: scenarioMultiFactorAnomaly(); break;
            case 4: scenarioSystemOverload(); break;
            case 5: scenarioGlobalEmergency(); break;
            case 6: runFullSimulation(); break;
        }
        cout<<endl;
    }
}
