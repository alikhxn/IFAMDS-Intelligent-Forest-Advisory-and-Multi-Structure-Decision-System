/*
Is file mein event memory aur temporal layer hain.
Basically hum yahan events ko linked lists (singly, doubly, circular) mein save karte hain.
Takay pichlay events yaad rakh sakein aur anomalies check kar sakein.
Raw events, verified events, anomalies aur corrected events ki alag alag lists hain. Is se hum pichle aur agle events mein ghoom bhi sakte hain (forward/backward traversal) aur sync bhi kar sakte hain.
*/

#include "EventMemory.h"

// sab pointers aur counts ko start mein null ya zero karte hain
EventMemory::EventMemory() {
    rawHead = nullptr;      
    rawCount = 0;
    verifiedHead = nullptr; 
    verifiedCount = 0;
    anomalyHead = nullptr;  
    anomalyCount = 0;

    forwardHead = nullptr;  
    forwardTail = nullptr;
    backwardHead = nullptr; 
    backwardTail = nullptr;
    syncHead = nullptr;     
    syncTail = nullptr;

    localLoopHead = nullptr;     
    localLoopSize = 0;
    systemLoopHead = nullptr;    
    systemLoopSize = 0;
    emergencyLoopHead = nullptr; 
    emergencyLoopSize = 0;
    stabilityLoopHead = nullptr; 
    stabilityLoopSize = 0;
}

// jab object destroy ho tou sari memory free karni hai warna memory leak ho jaye ga
EventMemory::~EventMemory() {
    
    // singly linked lists delete kar rahay
    for(; rawHead != nullptr; ) { 
        SinglyNode* t = rawHead; 
        rawHead = rawHead->next; 
        delete t; 
    }
    
    for(; verifiedHead != nullptr; ) { 
        SinglyNode* t = verifiedHead; 
        verifiedHead = verifiedHead->next; 
        delete t; 
    }
    
    for(; anomalyHead != nullptr; ) { 
        SinglyNode* t = anomalyHead; 
        anomalyHead = anomalyHead->next; 
        delete t; 
    }

    // ab doubly linked lists delete 
    for(; forwardHead != nullptr; ) { 
        DoublyNode* t = forwardHead; 
        forwardHead = forwardHead->next; 
        delete t; 
    }
    
    for(; backwardHead != nullptr; ) { 
        DoublyNode* t = backwardHead; 
        backwardHead = backwardHead->next; 
        delete t; 
    }
    
    for(; syncHead != nullptr; ) { 
        DoublyNode* t = syncHead; 
        syncHead = syncHead->next; 
        delete t; 
    }

    // circular linked lists ko delete 
    auto cleanCircular = [](CircularNode*& head, int size) {
        if (!head) {
            return;
        }
        CircularNode* curr = head;
        int i = 0;

        while (i < size) {
            CircularNode* t = curr;
            curr = curr->next;
            delete t;
            i++;
        }
        head = nullptr;
    };
    
    // saari circular list saaf kardi
    cleanCircular(localLoopHead, localLoopSize);
    cleanCircular(systemLoopHead, systemLoopSize);
    cleanCircular(emergencyLoopHead, emergencyLoopSize);
    cleanCircular(stabilityLoopHead, stabilityLoopSize);
}

// singly list ke start mein naya event dalne ke liye
// Time Complexity: O(1) - inserts at head (constant time)
void EventMemory::insertSingly(SinglyNode*& head, Event e, int& count) {
    SinglyNode* newNode = new SinglyNode(e);
    newNode->next = head; 
    // naya node shuru mein agaya
    head = newNode;
    count++; 
}

// list print karwanay wala function
// Time Complexity: O(n) - traverses entire list to display
void EventMemory::displaySingly(SinglyNode* head, const char* label) {
    printHeader(label);
    if (!head) {
        cout<<"  (empty)"<<endl;
        return;
    }
    SinglyNode* curr = head;
    int idx = 0;
    
    // loop jab tak list khatam na ho
    for(; curr != nullptr; ) {
        cout<<"  ["<<idx<<"] Zone="<<curr->data.zoneId
            <<" | Value="<<curr->data.value
            <<" | Time="<<curr->data.timestamp
            <<" | Type=";
             
        if (curr->data.type == RAW_EVENT) {
            cout<<"RAW";
        } else if (curr->data.type == VERIFIED_EVENT) {
            cout<<"VERIFIED";
        } else if (curr->data.type == ANOMALY_EVENT) {
            cout<<"ANOMALY";
        } else if (curr->data.type == CORRECTED_EVENT) {
            cout<<"CORRECTED";
        }
        
        cout<<endl;
        curr = curr->next; 
        idx++;
    }
    cout<<"  Total: "<<idx<<" events."<<endl;
}

// doubly linked list ke tail mein node daal rahay
// Time Complexity: O(1) - inserts at tail with direct pointer access
void EventMemory::insertDoubly(DoublyNode*& head, DoublyNode*& tail, Event e) {
    DoublyNode* newNode = new DoublyNode(e);
    if (!head) {
        
        head = tail = newNode;
    } else {
        
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

// circular linked list mein dalna hai
// Time Complexity: O(n) - must traverse to find last node in circular list
void EventMemory::insertCircular(CircularNode*& head, Event e, int& size) {
    CircularNode* newNode = new CircularNode(e);
    if (!head) {
        head = newNode;
        newNode->next = head; 
    } else {
        CircularNode* curr = head;
        for(; curr->next != head; ) {
            curr = curr->next;
        }
        curr->next = newNode;
        newNode->next = head;
    }
    size++;
}

// circular loop mein N cycles chalane ke liye
// Time Complexity: O(size * cycles) - visits each node for each cycle
void EventMemory::runCircularLoop(CircularNode* head, int size, int cycles, const char* label) {
    printHeader(label);
    if (!head || size == 0) {
        cout<<"  (no events in loop)"<<endl;
        return;
    }

    CircularNode* curr = head;
    int totalSteps = size * cycles;
    cout<<"  Running "<<cycles<<" cycle(s) over "<<size<<" events..."<<endl;

    int i = 0;
    while (i < totalSteps) {
        int cycle = (i / size) + 1; 
        int step  = (i % size) + 1; // current step us cycle ka
        cout<<"  Cycle "<<cycle<<" Step "<<step
            <<" | Zone="<<curr->data.zoneId
            <<" | Value="<<curr->data.value
            <<" | Time="<<curr->data.timestamp<<endl;
        curr = curr->next; 
        i++;
    }
    cout<<"  >> Monitoring complete."<<endl;
}

bool EventMemory::isNoisy(Event current, Event previous) {
    return abs(current.value - previous.value) >= NOISE_DELTA;
}

// danger check, fire wagaira ke liye
bool EventMemory::isAnomaly(Event e) {
    return (e.value > TEMP_THRESHOLD || e.value > SMOKE_THRESHOLD);
}


// RAW EVENTS SECTION
// Time Complexity: O(1) - inserts at head of singly linked list
void EventMemory::storeRawEvent(Event e) {
    e.type = RAW_EVENT;
    insertSingly(rawHead, e, rawCount);
    cout<<"  [L1-RAW] Stored: Zone="<<e.zoneId
        <<" Value="<<e.value<<" Time="<<e.timestamp<<endl;
}

// Time Complexity: O(n) - traverses n events in raw stream
void EventMemory::displayRawStream() {
    displaySingly(rawHead, "L1: Raw Event Stream");
}


// VERIFIED EVENTS SECTION
// Time Complexity: O(1) - inserts at head of singly linked list
void EventMemory::storeVerifiedEvent(Event e) {
    e.type = VERIFIED_EVENT;
    insertSingly(verifiedHead, e, verifiedCount);
    cout<<"  [L2-VERIFIED] Stored: Zone="<<e.zoneId
        <<" Value="<<e.value<<" Time="<<e.timestamp<<endl;
}

// Time Complexity: O(n) - traverses n events in verified stream
void EventMemory::displayVerifiedStream() {
    displaySingly(verifiedHead, "L2: Verified Event Stream");
}


// ANOMALY EVENTS SECTION
// Time Complexity: O(1) - inserts at head of singly linked list
void EventMemory::storeAnomalyEvent(Event e) {
    e.type = ANOMALY_EVENT;
    insertSingly(anomalyHead, e, anomalyCount); // danger wali list mein
    cout<<"  [L3-ANOMALY] Stored: Zone="<<e.zoneId
        <<" Value="<<e.value<<" Time="<<e.timestamp<<endl;
}

// Time Complexity: O(n) - traverses n events in anomaly stream
void EventMemory::displayAnomalyStream() {
    displaySingly(anomalyHead, "L3: Anomaly Event Stream");
}


// FORWARD CORRECTION SECTION
// Time Complexity: O(1) - inserts at tail of doubly linked list
void EventMemory::addForwardCorrectionEvent(Event e) {
    e.type = CORRECTED_EVENT;
    insertDoubly(forwardHead, forwardTail, e);
    cout<<"  [L4-FORWARD] Added correction event: Zone="<<e.zoneId
        <<" Value="<<e.value<<endl;
}

// shuru se aakhir tak jana hai
// Time Complexity: O(n) - traverses entire doubly linked list forward
void EventMemory::traverseForward() {
    printHeader("L4: Forward Traversal (Head -> Tail)");
    if (!forwardHead) {
        cout<<"  (no events in forward chain)"<<endl;
        return;
    }
    DoublyNode* curr = forwardHead;
    int idx = 0;
    
    for(; curr != nullptr; ) {
        cout<<"  ["<<idx<<"] Zone="<<curr->data.zoneId
            <<" | Value="<<curr->data.value
            <<" | Time="<<curr->data.timestamp<<endl;
        curr = curr->next;
        idx++;
    }
}

// value theek kar rahe aagay walon ki
// Time Complexity: O(n) - traverses forward chain to find and update events
void EventMemory::applyForwardCorrection(int timestamp, double newValue) {
    DoublyNode* curr = forwardHead;
    for(; curr != nullptr; ) {
        if (curr->data.timestamp >= timestamp) {
            cout<<"  [CORRECT] Time="<<curr->data.timestamp
                <<" | Old="<<curr->data.value
                <<" | New="<<newValue<<endl;
            curr->data.value = newValue; // change the value
        }
        curr = curr->next;
    }
}


// BACKWARD CORRECTION SECTION
// Time Complexity: O(1) - inserts at tail of doubly linked list
void EventMemory::addBackwardCorrectionEvent(Event e) {
    e.type = CORRECTED_EVENT;
    insertDoubly(backwardHead, backwardTail, e);
    cout<<"  [L5-BACKWARD] Added correction event: Zone="<<e.zoneId
        <<" Value="<<e.value<<endl;
}

// ulta ghoomne ke liye tail se head
// Time Complexity: O(n) - traverses entire doubly linked list backward
void EventMemory::traverseBackward() {
    printHeader("L5: Backward Traversal (Tail -> Head)");
    if (!backwardTail) {
        cout<<"  (no events in backward chain)"<<endl;
        return;
    }
    DoublyNode* curr = backwardTail;
    int idx = 0;
    for(; curr != nullptr; ) {
        cout<<"  ["<<idx<<"] Zone="<<curr->data.zoneId
            <<" | Value="<<curr->data.value
            <<" | Time="<<curr->data.timestamp<<endl;
        curr = curr->prev; // peeche ka rasta
        idx++;
    }
}

// pichli values ko sahi karne ke liye
// Time Complexity: O(n) - traverses backward chain to find and update events
void EventMemory::applyBackwardCorrection(int timestamp, double newValue) {
    DoublyNode* curr = backwardTail;
    for(; curr != nullptr; ) {
        if (curr->data.timestamp <= timestamp) {
            cout<<"  [CORRECT] Time="<<curr->data.timestamp
                <<" | Old="<<curr->data.value
                <<" | New="<<newValue<<endl;
            curr->data.value = newValue;
        }
        curr = curr->prev;
    }
}


// SYNC EVENTS SECTION
// Time Complexity: O(1) - inserts at tail of doubly linked list
void EventMemory::addSyncEvent(Event e) {
    insertDoubly(syncHead, syncTail, e);
    cout<<"  [L6-SYNC] Synced event: Zone="<<e.zoneId
        <<" Value="<<e.value<<endl;
}

// aik value ko sab par apply kar do
// Time Complexity: O(n) - traverses entire sync chain to update all nodes
void EventMemory::synchronizeAllStates() {
    printHeader("L6: State Synchronization");
    if (!syncTail) {
        cout<<"  (no events to synchronize)"<<endl;
        return;
    }
    
    // jo sabse latest hai wohi theek hoga
    double globalValue = syncTail->data.value;
    cout<<"  Synchronizing all events to global value: "<<globalValue<<endl;
    
    DoublyNode* curr = syncHead;
    for(; curr != nullptr; ) {
        curr->data.value = globalValue; // update kardi value
        cout<<"  [SYNCED] Time="<<curr->data.timestamp
            <<" => Value="<<curr->data.value<<endl;
        curr = curr->next;
    }
}


// CIRCULAR LOOPS SECTION
// Time Complexity: O(n) - finds end of circular list to insert
void EventMemory::addToLocalLoop(Event e) {
    insertCircular(localLoopHead, e, localLoopSize);
}

void EventMemory::runLocalMonitoring(int cycles) {
    runCircularLoop(localLoopHead, localLoopSize, cycles, "L7: Local Monitoring Loop");
}

// Time Complexity: O(n) - finds end of circular list to insert
void EventMemory::addToSystemLoop(Event e) {
    insertCircular(systemLoopHead, e, systemLoopSize);
}

void EventMemory::runSystemWideMonitoring(int cycles) {
    runCircularLoop(systemLoopHead, systemLoopSize, cycles, "L8: System-Wide Monitoring Loop");
}

// Time Complexity: O(n) - finds end of circular list to insert
void EventMemory::addToEmergencyLoop(Event e) {
    insertCircular(emergencyLoopHead, e, emergencyLoopSize);
}

void EventMemory::runEmergencyMonitoring(int cycles) {
    runCircularLoop(emergencyLoopHead, emergencyLoopSize, cycles, "L9: Emergency Monitoring Loop");
}

// Time Complexity: O(n) - finds end of circular list to insert
void EventMemory::addToStabilityLoop(Event e) {
    insertCircular(stabilityLoopHead, e, stabilityLoopSize);
}

void EventMemory::runStabilityMonitoring(int cycles) {
    runCircularLoop(stabilityLoopHead, stabilityLoopSize, cycles, "L10: Stability Monitoring Loop");
}


// MAIN ENTRY POINT FOR NEW EVENT
// event aaya to usko classify karke different lists me daalta hai
// Time Complexity: O(n) - includes O(1) raw store + O(n) circular list insertions
void EventMemory::storeEvent(Event e) {
    // pehlay raw mein dump karo
    storeRawEvent(e);

    // ab dekho khatra tou nahi
    if (isAnomaly(e)) {
        storeAnomalyEvent(e);
        return; // anomaly mili to bas, aage verify nai hoga
    }

    // kachra reading check kar rahay pichli se
    if (rawHead && rawHead->next) {
        if (isNoisy(e, rawHead->next->data)) {
            // jump zada hai to ye bekar hai
            cout<<"  [NOISE DETECTED] Value change too rapid. Skipping verified."<<endl;
            return;
        }
    }

    // sab theek laga to verified list mein dal diya
    storeVerifiedEvent(e);

    // agay peechey correction wale kaam ke liye chains me dala
    addForwardCorrectionEvent(e);
    addBackwardCorrectionEvent(e);
    addSyncEvent(e);

    // gold chakra monitoring wale loops me bhi fek dia
    addToLocalLoop(e);
    addToStabilityLoop(e);
}

// agar koi ajeeb si state ho toh last sahi wali wapas laye
// Time Complexity: O(1) - direct head access for last stable event
Event EventMemory::getLastStableEvent() {
    printHeader("Restoring Last Stable State");
    // jo verified hai wohi pakki baat hai
    if (verifiedHead) {
        cout<<"  Last stable event: Zone="<<verifiedHead->data.zoneId
            <<" Value="<<verifiedHead->data.value
            <<" Time="<<verifiedHead->data.timestamp<<endl;
        return verifiedHead->data;
    }
    cout<<"  [WARNING] No stable state available!"<<endl;
    return Event(); // khali event dedia
}
