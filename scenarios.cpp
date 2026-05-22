/*
 Is file mein hamare 5 scenarios likhay hue hain taake hum system ko test kar sakay.
 Har scenario aik masla create karta hai.
 Phir system un maslon ko khud solve karta hai using AI and data structures.
 Aakhir mein aik full simulation hai jo sare scenarios ek sath chala ke dikhati hai.
 */

#include "menu.h"

// first case
void Menu::scenarioCascadingFire() {
    printHeader("SCENARIO 1: Cascading Fire & Resource Conflict");
    cout<<"  Fire starts in Zone 3, spreading toward Zone 4 and Zone 6.\n"<<endl;

    execCtrl.saveCheckpoint("Before cascading fire scenario"); // pehle system save karna zaruri

    // fire lagai zone 3 me
    cout<<"  --- Step 1: Fire detected in Zone 3 ---"<<endl;
    envData.ingestSensorData(3, 60.0, 15.0, 85.0); 
    hashIdx.insertData(3, 60.0, 85.0, 15.0); 
    // data record kia
    Event e1(60.0, simTime++, 3, RAW_EVENT);
    eventMem.storeEvent(e1);
    execCtrl.updateZoneState(3, 60.0, 85.0, 15.0, EMERGENCY);   
    // status update kiya

    // problem pakra
    cout<<"\n  --- Step 2: Anomaly Detection ---"<<endl;
    envData.filterAnomalies(3);
    envData.compareWithBaseline(3);

    // emergency alert
    cout<<"\n  --- Step 3: Emergency Response Queue ---"<<endl;
    taskSched.addEmergencyTask(3, CRITICAL, "FIRE in Zone 3!");
    taskSched.addEmergencyTask(4, HIGH, "Fire approaching Zone 4");
    taskSched.addEmergencyTask(6, HIGH, "Fire approaching Zone 6");

    // ab BFS chala ke fire spread simulation
    cout<<"\n  --- Step 4: Fire Spread Simulation (BFS) ---"<<endl;
    routing.simulateFireSpread(3, 3);

    // main decision making and allocation ki logic
    cout<<"\n  --- Step 5: Decision & Resource Allocation ---"<<endl;
    double fireLevel = decTree.classifyFireLevel(60.0, 85.0);
    double risk = decTree.computeRiskScore(fireLevel, 85.0, 60.0);
    decTree.makeZoneLevelDecision(3, risk);
    decTree.allocateFirefightingResources(3); // firwfighter bhej diye

    // ab task clear karo
    cout<<"\n  --- Step 6: Processing Emergency Tasks ---"<<endl;
    taskSched.processNextTask();
    taskSched.processNextTask();

   
    cout<<"\n  --- Step 7: Final State ---"<<endl;
    execCtrl.displayCheckpoints();
    monitor.updateModuleLoad(0, 5, 8.0);
    monitor.updateModuleLoad(3, 3, 6.0);
    monitor.viewSystemHealth();

    cout<<"\n  >> Scenario 1 Complete."<<endl;
}

// case 2 sensors ka failure
void Menu::scenarioSensorFailure() {
    printHeader("SCENARIO 2: Sensor Failure & Reconstruction");
    cout<<"  Sensors in Zone 2 start sending bad data.\n"<<endl;

    execCtrl.saveCheckpoint("Before sensor failure scenario");

    // initially
    cout<<"  --- Step 1: Normal Readings ---"<<endl;
    envData.ingestSensorData(2, 26.0, 58.0, 2.0);
    envData.ingestSensorData(2, 27.0, 57.0, 3.0);

    // sensor may problem
    cout<<"\n  --- Step 2: Corrupted Readings ---"<<endl;
    envData.ingestSensorData(2, 150.0, -10.0, 200.0);  // na mumkin baat
    envData.ingestSensorData(2, 999.0, 0.0, 500.0);    // bilkul e ghalat

    cout<<"\n  --- Step 3: Noise Validation ---"<<endl;
    envData.validateAndFilterNoise(2);

    // as pass walo se idea liya k actual value kia thi
    cout<<"\n  --- Step 4: Spatial Interpolation ---"<<endl;
    envData.setSensorFailed(0, 2);  
    double estimated = envData.interpolateMissing(0, 2);
    cout<<"  Estimated value for failed cell: "<<estimated<<endl;

    // purana record theek kia
    cout<<"\n  --- Step 5: Backward Correction (Doubly Linked List) ---"<<endl;
    Event corrected(26.5, simTime, 2, CORRECTED_EVENT);
    eventMem.addBackwardCorrectionEvent(corrected);
    eventMem.traverseBackward();

    // return karna uper walay point pe wapis
    cout<<"\n  --- Step 6: State Rollback ---"<<endl;
    if (execCtrl.detectInconsistency()) {
        execCtrl.rollback();
    }

    // All is well
    cout<<"\n  --- Step 7: Restore Stable State ---"<<endl;
    eventMem.getLastStableEvent();

    cout<<"\n  >> Scenario 2 Complete."<<endl;
}

// case3
void Menu::scenarioMultiFactorAnomaly() {
    printHeader("SCENARIO 3: Multi-Factor Anomaly Escalation");
    cout<<"  Multiple unusual events appear simultaneously.\n"<<endl;

    execCtrl.saveCheckpoint("Before multi-factor scenario");

   
    cout<<"  --- Step 1: Temperature Spike (Zone 1) ---"<<endl;
    envData.ingestSensorData(1, 50.0, 30.0, 40.0);
    hashIdx.insertData(1, 50.0, 40.0, 30.0);

    // zone 5 mein wildlife per effect
    cout<<"\n  --- Step 2: Wildlife Anomaly (Zone 5) ---"<<endl;
    envData.ingestSensorData(5, 35.0, 40.0, 20.0);

  
    cout<<"\n  --- Step 3: Human Activity (Zone 7) ---"<<endl;
    envData.ingestSensorData(7, 28.0, 50.0, 10.0);

    
    cout<<"\n  --- Step 4: Multi-Factor Decision Queue ---"<<endl;
    taskSched.addMultiFactorTask(1, "Temp spike + anomaly in Zone 1");
    taskSched.addMultiFactorTask(5, "Wildlife anomaly in Zone 5");
    taskSched.addMultiFactorTask(7, "Human intrusion in Zone 7");

    // combining them together
    cout<<"\n  --- Step 5: Combined Risk Assessment ---"<<endl;
    double risks[MAX_ZONES] = {0}; // saray zero
    risks[1] = decTree.computeRiskScore(0.6, 40.0, 50.0);
    risks[5] = decTree.computeRiskScore(0.3, 20.0, 35.0);
    risks[7] = decTree.computeRiskScore(0.2, 10.0, 28.0);

    cout<<"\n  --- Step 6: Regional Decision ---"<<endl;
    decTree.processRegionalDecision(risks, MAX_ZONES);

    cout<<"\n  --- Step 7: Escalation Check ---"<<endl;
    
    int z = 0;
    while (z < MAX_ZONES) {
        if (risks[z] > RISK_THRESHOLD) {
            taskSched.escalateToEmergency(z); 
            // emergency laga di
        }
        z++;
    }

    cout<<"\n  >> Scenario 3 Complete."<<endl;
}

// case4
void Menu::scenarioSystemOverload() {
    printHeader("SCENARIO 4: System Overload & Load Redistribution");
    cout<<"  Flooding the system with simultaneous updates.\n"<<endl;

    execCtrl.saveCheckpoint("Before overload scenario");

    cout<<"  --- Step 1: Flooding Queues ---"<<endl;
    
    int i = 0;
    while (i < 30) {
        char desc[100];
        strcpy(desc, "Auto-task-");
        char numBuf[12];
        int n = i, len = 0;
        
        if (n == 0) { 
            numBuf[0] = '0'; 
            len = 1; 
        } else { 
            for(; n > 0; ) {                            // using for loop many a times as ali bin and i are more comfortable with it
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
        
        strcat(desc, numBuf);
        int zone = i % MAX_ZONES;
        
        if (i < 15) {
            taskSched.addRoutineTask(zone, desc);
        } else {
            taskSched.addSurveillanceTask(zone, desc); 
        }
        i++;
    }

    // queue status
    cout<<"\n  --- Step 2: Queue Status ---"<<endl;
    taskSched.displayAllQueues();

    // load check
    cout<<"\n  --- Step 3: System Load ---"<<endl;
    monitor.updateModuleLoad(3, 30, 15.0);  // machine phas gai idhr
    monitor.monitorSystemLoad();

    cout<<"\n  --- Step 4: Bottleneck Detection ---"<<endl;
    monitor.detectBottlenecks();

    cout<<"\n  --- Step 5: Pause Non-Critical ---"<<endl;
    taskSched.pauseProcessing();

    // tasks balance
    cout<<"\n  --- Step 6: Load Balancing ---"<<endl;
    taskSched.balanceLoad();

    cout<<"\n  --- Step 7: Resume Processing ---"<<endl;
    taskSched.resumeProcessing();
    
    int k = 0;
    while (k < 5) {
        taskSched.processNextTask();
        k++;
    }

    cout<<"\n  --- Step 8: Post-Optimization ---"<<endl;
    monitor.optimizePerformance();
    monitor.viewSystemHealth();

    cout<<"\n  >> Scenario 4 Complete."<<endl;
}

// case5
void Menu::scenarioGlobalEmergency() {
    printHeader("SCENARIO 5: Global Multi-Zone Emergency");
    cout<<"  Large-scale emergency across multiple zones.\n"<<endl;

    execCtrl.saveCheckpoint("Before global emergency scenario");

    cout<<"  --- Step 1: Multi-Zone Emergency Data ---"<<endl;
    
    int z = 0;
    while (z < 5) {
        double temp = 55.0 + z * 5;
        double smoke = 80.0 + z * 3;
        envData.ingestSensorData(z, temp, 10.0, smoke);
        hashIdx.insertData(z, temp, smoke, 10.0);
        execCtrl.updateZoneState(z, temp, smoke, 10.0, EMERGENCY); 
        // alert baj gaya

        Event e(temp, simTime++, z, RAW_EVENT);
        eventMem.storeEvent(e);

        // loop mein ghumtay rahain ge check karne ko
        eventMem.addToEmergencyLoop(e);
        eventMem.addToSystemLoop(e);
        z++;
    }

    cout<<"\n  --- Step 2: Emergency Monitoring Loop ---"<<endl;
    eventMem.runEmergencyMonitoring(2);

    // pooray forest ka score
    cout<<"\n  --- Step 3: Global Risk Assessment ---"<<endl;
    double risks[MAX_ZONES] = {0};
    
    int zz = 0;
    while (zz < 5) {
        double t = envData.getCurrentTemp(zz);
        double s = envData.getCurrentSmoke(zz);
        double f = decTree.classifyFireLevel(t, s);
        risks[zz] = decTree.computeRiskScore(f, s, t);
        zz++;
    }

    cout<<"\n  --- Step 4: Global Emergency Decision ---"<<endl;
    decTree.triggerGlobalEmergency(risks, MAX_ZONES);

    // states level
    cout<<"\n  --- Step 5: State Synchronization ---"<<endl;
    eventMem.synchronizeAllStates();

    cout<<"\n  --- Step 6: State Validation ---"<<endl;
    if (!execCtrl.validateCurrentState()) {
        execCtrl.attemptRecovery();
    }

    cout<<"\n  --- Step 7: Evacuation Route ---"<<endl;
    
    int m = 0;
    while (m < 5) {
        routing.updateFireAwarePaths(m, 0.8);
        m++;
    }
    routing.computeSafePath(0, 9); 

    cout<<"\n  --- Step 8: Final System Health ---"<<endl;
    monitor.updateModuleLoad(0, 5, 12.0);
    monitor.updateModuleLoad(5, 5, 10.0);
    monitor.viewSystemHealth();
    execCtrl.displayExecutionLog();

    cout<<"\n  >> Scenario 5 Complete."<<endl;
}

//  FULL SYSTEM SIMULATION

void Menu::runFullSimulation() {
    printHeader("RUNNING FULL SYSTEM SIMULATION");
    cout<<"  Executing all 5 scenarios sequentially...\n"<<endl;

    scenarioCascadingFire(); // 1st
    cout<<"\n  Press Enter for next scenario..."; cin.ignore(); cin.get();

    scenarioSensorFailure(); // 2nd
    cout<<"\n  Press Enter for next scenario..."; cin.ignore(); cin.get();

    scenarioMultiFactorAnomaly(); // 3rd
    cout<<"\n  Press Enter for next scenario..."; cin.ignore(); cin.get();

    scenarioSystemOverload(); // 4th
    cout<<"\n  Press Enter for next scenario..."; cin.ignore(); cin.get();

    scenarioGlobalEmergency(); // 5th

    printHeader("FULL SIMULATION COMPLETE");
    cout<<"  All 5 scenarios executed successfully."<<endl;
    
    // final report
    monitor.viewSystemHealth();
    execCtrl.displayCheckpoints();
}
