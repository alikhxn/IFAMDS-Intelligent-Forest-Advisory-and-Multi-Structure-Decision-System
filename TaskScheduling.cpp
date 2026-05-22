/*
Is file mein task scheduling aur priority queues handle hoti hain.
Mukhtalif qisam ke tasks ke liye alag alag queues hain (Routine, Surveillance, Emergency, Multi-factor).
Emergency queue mein tasks unki priority (zaroorat) ke hisab se sort ho jate hain.
Agar koi queue zayada bhar jaye tou load balancing hoti hai.
Yahan arrays use ho rahi hain as circular aur priority queues.
*/

#include "TaskScheduling.h"

// constructor yahan hai, pointers set kar rahe
TaskScheduling::TaskScheduling() {
    routineFront = 0; 
    routineRear = -1; 
    routineCount = 0;
    survFront = 0;    
    survRear = -1;    
    survCount = 0;
    multiFront = 0;   
    multiRear = -1;   
    multiCount = 0;
    emergencyCount = 0;
    nextTaskId = 1; // start task id
}

// ROUTINE QUEUE KI BAAT 

// naya routine kaam dalna ho queue mein
// Time Complexity: O(1) - circular queue enqueue (constant time)
void TaskScheduling::addRoutineTask(int zoneId, const char* desc) {
    if (routineCount >= MAX_QUEUE_SIZE) {
        // queue bhari hui hai
        cout << "  [WARNING] Routine queue is full!" << endl;
        return;
    }

    routineRear = (routineRear + 1) % MAX_QUEUE_SIZE; // circular bna raha
    routineQueue[routineRear].taskId = nextTaskId++;
    routineQueue[routineRear].type = ROUTINE_TASK;
    routineQueue[routineRear].priority = NORMAL; // normal sa kaam
    routineQueue[routineRear].zoneId = zoneId;
    routineQueue[routineRear].timestamp = nextTaskId;
    strcpy(routineQueue[routineRear].description, desc); // baat likh di
    routineCount++; // banda barh gaya queue mein

    cout << "  [Q1-ENQUEUE] Task #" << routineQueue[routineRear].taskId
         << " | Zone " << zoneId << " | " << desc << endl;
}

// agla routine kaam nikalo process karne ko
// Time Complexity: O(1) - circular queue dequeue (constant time)
Task TaskScheduling::processRoutineTask() {
    if (routineCount == 0) {
        // kuch nahi hai krne ko
        cout << "  [Q1] No routine tasks to process." << endl;
        return Task();
    }

    Task t = routineQueue[routineFront]; // top wala uthaya
    routineFront = (routineFront + 1) % MAX_QUEUE_SIZE;
    routineCount--; // size kam kiya

    cout << "  [Q1-DEQUEUE] Processed Task #" << t.taskId
         << " | Zone " << t.zoneId << " | " << t.description << endl;
    return t; // return kar dia task
}

// routine queue show karna
void TaskScheduling::displayRoutineQueue() {
    printHeader("Q1: Routine Monitoring Queue");
    if (routineCount == 0) {
        cout << "  (empty)" << endl;
        return;
    }

    cout << "  Count: " << routineCount << endl;
    int idx = routineFront;
    
    int i = 0;
    while (i < routineCount) {
        // sabko print karta ja raha hai
        cout << "  [" << i << "] Task #" << routineQueue[idx].taskId
             << " | Zone " << routineQueue[idx].zoneId
             << " | " << routineQueue[idx].description << endl;
        idx = (idx + 1) % MAX_QUEUE_SIZE;
        i++;
    }
}


// SURVEILLANCE QUEUE KI BAAT 

// surveillance wala naya task dalna
// Time Complexity: O(1) - circular queue enqueue (constant time)
void TaskScheduling::addSurveillanceTask(int zoneId, const char* desc) {
    if (survCount >= MAX_QUEUE_SIZE) {
        cout << "  [WARNING] Surveillance queue is full!" << endl;
        return;
    }

    survRear = (survRear + 1) % MAX_QUEUE_SIZE;
    surveillanceQueue[survRear].taskId = nextTaskId++;
    surveillanceQueue[survRear].type = SURVEILLANCE_TASK;
    surveillanceQueue[survRear].priority = HIGH; // thora imp hai
    surveillanceQueue[survRear].zoneId = zoneId;
    surveillanceQueue[survRear].timestamp = nextTaskId;
    strcpy(surveillanceQueue[survRear].description, desc);
    survCount++;

    cout << "  [Q2-ENQUEUE] Task #" << surveillanceQueue[survRear].taskId
         << " | Zone " << zoneId << " | " << desc << endl;
}

// nikalnay wala function
// Time Complexity: O(1) - circular queue dequeue (constant time)
Task TaskScheduling::processSurveillanceTask() {
    if (survCount == 0) {
        cout << "  [Q2] No surveillance tasks to process." << endl;
        return Task();
    }

    Task t = surveillanceQueue[survFront];
    survFront = (survFront + 1) % MAX_QUEUE_SIZE;
    survCount--;

    cout << "  [Q2-DEQUEUE] Processed Task #" << t.taskId
         << " | Zone " << t.zoneId << " | " << t.description << endl;
    return t;
}

// dikhane wala function
void TaskScheduling::displaySurveillanceQueue() {
    printHeader("Q2: Continuous Surveillance Queue");
    if (survCount == 0) {
        cout << "  (empty)" << endl;
        return;
    }

    cout << "  Count: " << survCount << endl;
    int idx = survFront;
    
    int i = 0;
    while (i < survCount) {
        cout << "  [" << i << "] Task #" << surveillanceQueue[idx].taskId
             << " | Zone " << surveillanceQueue[idx].zoneId
             << " | " << surveillanceQueue[idx].description << endl;
        idx = (idx + 1) % MAX_QUEUE_SIZE;
        i++;
    }
}


// EMERGENCY QUEUE KI BAAT (Khatarnaak)

// emergency task dalna with priority
// Time Complexity: O(n) - linear search for insertion position + O(n) shift = O(n)
void TaskScheduling::addEmergencyTask(int zoneId, Priority p, const char* desc) {
    if (emergencyCount >= MAX_QUEUE_SIZE) {
        cout << "  [WARNING] Emergency queue is full!" << endl;
        return;
    }

    Task newTask;
    newTask.taskId = nextTaskId++;
    newTask.type = EMERGENCY_TASK;
    newTask.priority = p; // iski priority khud tay karni parti hai
    newTask.zoneId = zoneId;
    newTask.timestamp = nextTaskId;
    strcpy(newTask.description, desc);

    // sahi jagah dhundh raha insert karne ki (sorting jaisa scene)
    int insertPos = emergencyCount;
    int i = 0;
    while (i < emergencyCount) {
        if (p > emergencyQueue[i].priority) {
            insertPos = i; // jagah mil gai kahan ghusna hai
            break;
        }
        i++;
    }

    // agay khiskao elements ko jaga banane ke lie
    int j = emergencyCount;
    while (j > insertPos) {
        emergencyQueue[j] = emergencyQueue[j - 1];
        j--;
    }

    emergencyQueue[insertPos] = newTask; // wahan dal diya
    emergencyCount++;

    cout << "  [Q3-ENQUEUE] Task #" << newTask.taskId
         << " | Zone " << zoneId << " | Priority=" << priorityToString(p)
         << " | " << desc << endl;
}

// sab se zaruri task uper hota hai, direct nikal lo
// Time Complexity: O(n) - must shift all elements after dequeue
Task TaskScheduling::processEmergencyTask() {
    if (emergencyCount == 0) {
        cout << "  [Q3] No emergency tasks to process." << endl;
        return Task();
    }

    Task t = emergencyQueue[0]; // first wala utha lia

    // ab sabko piche shift karna pare ga
    int i = 0;
    while (i < emergencyCount - 1) {
        emergencyQueue[i] = emergencyQueue[i + 1];
        i++;
    }
    emergencyCount--;

    cout << "  [Q3-DEQUEUE] Processed Task #" << t.taskId
         << " | Zone " << t.zoneId << " | Priority="
         << priorityToString(t.priority) << " | " << t.description << endl;
    return t;
}

void TaskScheduling::displayEmergencyQueue() {
    printHeader("Q3: Emergency Response Queue (Priority)");
    if (emergencyCount == 0) {
        cout << "  (empty)" << endl;
        return;
    }

    cout << "  Count: " << emergencyCount << endl;
    
    int i = 0;
    while (i < emergencyCount) {
        cout << "  [" << i << "] Task #" << emergencyQueue[i].taskId
             << " | Zone " << emergencyQueue[i].zoneId
             << " | Priority=" << priorityToString(emergencyQueue[i].priority)
             << " | " << emergencyQueue[i].description << endl;
        i++;
    }
}


// MULTI FACTOR QUEUE

// bohot sari cheezo ko dekh kr banaya task
void TaskScheduling::addMultiFactorTask(int zoneId, const char* desc) {
    if (multiCount >= MAX_QUEUE_SIZE) {
        cout << "  [WARNING] Multi-factor queue is full!" << endl;
        return;
    }

    multiRear = (multiRear + 1) % MAX_QUEUE_SIZE;
    multiFactorQueue[multiRear].taskId = nextTaskId++;
    multiFactorQueue[multiRear].type = MULTI_FACTOR_TASK;
    multiFactorQueue[multiRear].priority = HIGH;
    multiFactorQueue[multiRear].zoneId = zoneId;
    multiFactorQueue[multiRear].timestamp = nextTaskId;
    strcpy(multiFactorQueue[multiRear].description, desc);
    multiCount++;

    cout << "  [Q4-ENQUEUE] Task #" << multiFactorQueue[multiRear].taskId
         << " | Zone " << zoneId << " | " << desc << endl;
}

Task TaskScheduling::processMultiFactorTask() {
    if (multiCount == 0) {
        cout << "  [Q4] No multi-factor tasks to process." << endl;
        return Task();
    }

    Task t = multiFactorQueue[multiFront];
    multiFront = (multiFront + 1) % MAX_QUEUE_SIZE;
    multiCount--;

    cout << "  [Q4-DEQUEUE] Processed Task #" << t.taskId
         << " | Zone " << t.zoneId << " | " << t.description << endl;
    return t;
}

void TaskScheduling::displayMultiFactorQueue() {
    printHeader("Q4: Multi-Factor Decision Queue");
    if (multiCount == 0) {
        cout << "  (empty)" << endl;
        return;
    }

    cout << "  Count: " << multiCount << endl;
    int idx = multiFront;
    
    int i = 0;
    while (i < multiCount) {
        cout << "  [" << i << "] Task #" << multiFactorQueue[idx].taskId
             << " | Zone " << multiFactorQueue[idx].zoneId
             << " | " << multiFactorQueue[idx].description << endl;
        idx = (idx + 1) % MAX_QUEUE_SIZE;
        i++;
    }
}


// AAM FUNCTION WALA PART

// sabsay zaroori kaam pehlay nikalna
// Time Complexity: O(1) to check empty, O(n) if emergency queue processing needed
Task TaskScheduling::processNextTask() {
    // order dekho, emergency phr surv phr multi phr routine
    if (emergencyCount > 0) {
        cout << "  >> Processing from EMERGENCY queue (highest priority)..." << endl;
        return processEmergencyTask();
    }
    if (survCount > 0) {
        cout << "  >> Processing from SURVEILLANCE queue..." << endl;
        return processSurveillanceTask();
    }
    if (multiCount > 0) {
        cout << "  >> Processing from MULTI-FACTOR queue..." << endl;
        return processMultiFactorTask();
    }
    if (routineCount > 0) {
        cout << "  >> Processing from ROUTINE queue..." << endl;
        return processRoutineTask();
    }

    cout << "  >> All queues empty. No tasks to process." << endl; // farigh
    return Task();
}

// kisi zone ka routine kaam emergency me badalna
void TaskScheduling::escalateToEmergency(int zoneId) {
    printHeader("Priority Switching");
    int moved = 0;
    int newRoutineCount = 0;
    Task tempQueue[MAX_QUEUE_SIZE];

    int idx = routineFront;
    int i = 0;
    // scan mar rahay aur move kar rahay
    while (i < routineCount) {
        if (routineQueue[idx].zoneId == zoneId) {
            addEmergencyTask(zoneId, CRITICAL, routineQueue[idx].description);
            moved++; // transfer hogaya
        } else {
            tempQueue[newRoutineCount++] = routineQueue[idx]; // wese hi rehne dia
        }
        idx = (idx + 1) % MAX_QUEUE_SIZE;
        i++;
    }

    // wapis setup kar rahay routine queue ko
    routineFront = 0;
    routineRear = newRoutineCount - 1;
    routineCount = newRoutineCount;
    
    int k = 0;
    while (k < newRoutineCount) {
        routineQueue[k] = tempQueue[k]; // copy mara wapis
        k++;
    }

    cout << "  >> Escalated " << moved << " tasks from Zone " << zoneId
         << " to emergency queue." << endl;
}

// agar aik queue pe zayada boj aagya ho
// Time Complexity: O(n) - moves up to n tasks between queues
void TaskScheduling::balanceLoad() {
    printHeader("Load Balancing");
    int total = getTotalTasks();
    int maxPerQueue = MAX_QUEUE_SIZE / 2;

    cout << "  Current load: Routine=" << routineCount
         << " | Surveillance=" << survCount
         << " | Emergency=" << emergencyCount
         << " | Multi-Factor=" << multiCount
         << " | Total=" << total << endl;

    // routine barh gayi tou usko divide kardo
    if (routineCount > maxPerQueue && survCount < maxPerQueue) {
        int toMove = (routineCount - maxPerQueue);
        cout << "  Moving " << toMove << " tasks from Routine to Surveillance for balance." << endl;
        
        int i = 0;
        while (i < toMove) {
            Task t = processRoutineTask();
            addSurveillanceTask(t.zoneId, t.description); // idhar daal dia
            i++;
        }
    }

    cout << "  >> Load balancing complete." << endl;
}

// system rokna
void TaskScheduling::pauseProcessing() {
    printHeader("Processing Paused");
    cout << "  All queues frozen. No dequeue operations until resumed." << endl;
    cout << "  Pending tasks: " << getTotalTasks() << endl;
}

// wapis start karna
void TaskScheduling::resumeProcessing() {
    printHeader("Processing Resumed");
    cout << "  All queues active. Processing will continue." << endl;
}

// sari queues ki summary dekho
void TaskScheduling::displayAllQueues() {
    printHeader("All Queues Summary");
    cout << "  Q1 Routine:      " << routineCount << " tasks" << endl;
    cout << "  Q2 Surveillance:  " << survCount << " tasks" << endl;
    cout << "  Q3 Emergency:     " << emergencyCount << " tasks" << endl;
    cout << "  Q4 Multi-Factor:  " << multiCount << " tasks" << endl;
    cout << "  Total:            " << getTotalTasks() << " tasks" << endl;
}

// total ginti return karne k lie
int TaskScheduling::getTotalTasks() {
    return routineCount + survCount + emergencyCount + multiCount;
}
