/*
Is file mein execution control aur rollback system ka logic hai.
Hum stack use kar ke checkpoints banate hain taake agar system crash ho ya
ajeeb (inconsistent) readings ayein tou hum peechay ja sakein.
Saari states (temp, smoke, humidity) save hoti hain aur logs maintain hote hain.
Agar sensor fail ho aur contradictory data day tou auto recovery se purana safe state wapis ata hai.
 */

#include "ExecControl.h"

// constructor mein variables clear kar rahay
ExecControl::ExecControl() {
    stackTop = -1; // stack khali hai
    logCount = 0; // koi log nai abhi
    currentTimestamp = 0; // time shuru se zero
}

// checkpoint ko push karne ka tarika
// Time Complexity: O(1) - stack push with direct array access
void ExecControl::saveCheckpoint(const char* desc) {
    if (isStackFull()) {
        // agar stack main jagah nahi bachi
        cout<<"  [WARNING] Checkpoint stack is full! Cannot save."<<endl;
        return;
    }

    stackTop++; // pointer agay barhaya
    checkpointStack[stackTop] = currentState; // state copy kar di
    checkpointStack[stackTop].timestamp = currentTimestamp++; // time note kia
    checkpointStack[stackTop].isValid = true; // status okay
    strcpy(checkpointStack[stackTop].description, desc); // naam rakh dia checkpoint ka

    cout<<"  [CHECKPOINT SAVED] #"<<stackTop<<" | \""<<desc
        <<"\" | Time="<<checkpointStack[stackTop].timestamp<<endl;

    logStep("Checkpoint saved", true, stackTop); // log me bhi daal do
}

// ghalti hone pe purani state nikalte (pop)
// Time Complexity: O(1) - stack pop with direct array access + O(z) for zone display
bool ExecControl::rollback() {
    printHeader("System Rollback");
    if (isStackEmpty()) {
        // peeche jane ka rasta nai bacha
        cout<<"  [ERROR] No checkpoints to rollback to!"<<endl;
        logStep("Rollback failed - empty stack", false, 0);
        return false;
    }

    currentState = checkpointStack[stackTop]; // state wapis ly aya
    cout<<"  [ROLLBACK] Restored to checkpoint #"<<stackTop
        <<" | \""<<checkpointStack[stackTop].description
        <<"\" | Time="<<checkpointStack[stackTop].timestamp<<endl;

    cout<<"  Restored zone states:"<<endl;
    
    int z = 0;
    // loop ghuma kar dekho sab states
    while (z < MAX_ZONES) {
        if (currentState.zoneTemps[z] != 0) {
            // zero nai hai tou valid reading hogi
            cout<<"    Zone "<<z<<": Temp="<<currentState.zoneTemps[z]
                <<"C | Smoke="<<currentState.zoneSmoke[z]
                <<" | Alert="<<alertToString(currentState.zoneAlerts[z])<<endl;
        }
        z++;
    }

    stackTop--; // pointer neechay laya gaya 
    logStep("Rollback successful", true, stackTop + 1);
    return true;
}

// bina nikale top state dekhne ke liye
// Time Complexity: O(1) - direct array access
SystemState ExecControl::peekCheckpoint() {
    if (isStackEmpty()) {
        cout<<"  [INFO] Stack is empty."<<endl;
        return SystemState(); // khali state dedia
    }
    return checkpointStack[stackTop];
}

// check stack khali tou nahi
// Time Complexity: O(1) - constant time comparison
bool ExecControl::isStackEmpty() {
    return stackTop == -1;
}

// check stack phat tou nai raha
// Time Complexity: O(1) - constant time comparison
bool ExecControl::isStackFull() {
    return stackTop >= MAX_CHECKPOINTS - 1;
}

// puray stack ka manzar dekho
// Time Complexity: O(n) where n = number of checkpoints in stack
void ExecControl::displayCheckpoints() {
    printHeader("Stored Checkpoints (Stack)");
    if (isStackEmpty()) {
        cout<<"  (no checkpoints saved)"<<endl;
        return;
    }

    cout<<"  Top of stack = "<<stackTop<<endl;
    
    int i = stackTop;
    // uper se neechay jana hai stack mein
    while (i >= 0) {
        cout<<"  ["<<i<<"] \""<<checkpointStack[i].description
            <<"\" | Time="<<checkpointStack[i].timestamp
            <<" | Valid=";
             
       
        if (checkpointStack[i].isValid) {
            cout<<"Yes";
        } else {
            cout<<"No";
        }
        cout<<endl;
        i--;
    }
}

// zone ki nayi surat e haal update karna
// Time Complexity: O(1) - direct array access by zone ID
void ExecControl::updateZoneState(int zoneId, double temp, double smoke, double humidity, AlertLevel alert) {
    if (zoneId < 0 || zoneId >= MAX_ZONES) {
        return; // id galat hai tou bahar
    }

    // values pakar kar set kardi current state mein
    currentState.zoneTemps[zoneId]    = temp;
    currentState.zoneSmoke[zoneId]    = smoke;
    currentState.zoneHumidity[zoneId] = humidity;
    currentState.zoneAlerts[zoneId]   = alert;
    currentState.isValid = true;

    cout<<"  [STATE UPDATE] Zone "<<zoneId<<": Temp="<<temp
        <<" | Smoke="<<smoke<<" | Alert="<<alertToString(alert)<<endl;
}

// abhi ki state lao
// Time Complexity: O(1) - returns copy of current state
SystemState ExecControl::getCurrentState() {
    return currentState;
}

// kya current state sach main possible hai ya nahi
// Time Complexity: O(z) where z = number of zones (constant MAX_ZONES)
bool ExecControl::validateCurrentState() {
    printHeader("Validating Current State");
    bool valid = true;

    int z = 0;
    while (z < MAX_ZONES) {
        // pagal sensors ki ulti sidhi values nikalni hain
        if (currentState.zoneTemps[z] < -50 || currentState.zoneTemps[z] > 150) {
            cout<<"  [INVALID] Zone "<<z<<" Temp="<<currentState.zoneTemps[z]
                <<" is outside physical limits!"<<endl;
            valid = false;
        }
        // garmi zada magar alert safe, yeh masla hai
        if (currentState.zoneTemps[z] > TEMP_THRESHOLD && currentState.zoneAlerts[z] == SAFE) {
            cout<<"  [INCONSISTENT] Zone "<<z<<" has high temp ("
                <<currentState.zoneTemps[z]<<") but alert is SAFE!"<<endl;
            valid = false; // alert ghalat set hua hai
        }
        z++;
    }

    if (valid) {
        cout<<"  >> State is valid and consistent."<<endl;
    }
    return valid;
}


// har action ka record banate rehna
// Time Complexity: O(1) amortized, O(n) if array shift needed
void ExecControl::logStep(const char* operation, bool success, double result) {
    if (logCount >= MAX_EXEC_STEPS) {
        // array full hojaye tou shift mardo
        int i = 1;
        while (i < MAX_EXEC_STEPS) {
            executionLog[i - 1] = executionLog[i]; // pichle wala gayab
            i++;
        }
        logCount = MAX_EXEC_STEPS - 1; // naye ke lie jagah bnai
    }

    // data set karna entry me
    executionLog[logCount].stepId = logCount;
    strcpy(executionLog[logCount].operation, operation);
    executionLog[logCount].successful = success;
    executionLog[logCount].resultValue = result;
    executionLog[logCount].timestamp = currentTimestamp;
    logCount++;
}

// history check karne wala
// Time Complexity: O(n) where n = number of logged steps
void ExecControl::displayExecutionLog() {
    printHeader("Execution History Log");
    if (logCount == 0) {
        // kuch kiya hi nahi abhi
        cout<<"  (no steps logged yet)"<<endl;
        return;
    }

    cout<<"  Step | Operation                          | Status  | Result"<<endl;
    cout<<"  -----|-----------------------------------|---------|-------"<<endl;
    
    int i = 0;
    while (i < logCount) {
        cout<<"  "<<executionLog[i].stepId<<"    | "
            <<executionLog[i].operation<<" | ";
             
        // phir se ternary replace kar dia if-else se
        if (executionLog[i].successful) {
            cout<<"OK     ";
        } else {
            cout<<"FAILED ";
        }
        
        cout<<" | "<<executionLog[i].resultValue<<endl;
        i++;
    }
}

// contradictory baatien pakadne ke lie
// Time Complexity: O(z) where z = number of zones (constant MAX_ZONES)
bool ExecControl::detectInconsistency() {
    printHeader("Inconsistency Detection");
    bool inconsistencyFound = false;

    int z = 0;
    while (z < MAX_ZONES) {
        // aag lagi ho aur pani (humidity) bhi zayada ho? suspicious
        if (currentState.zoneTemps[z] > TEMP_THRESHOLD && currentState.zoneHumidity[z] > 80) {
            cout<<"  [MISMATCH] Zone "<<z<<": High temp ("
                <<currentState.zoneTemps[z]<<"C) with high humidity ("
                <<currentState.zoneHumidity[z]<<"%) is contradictory."<<endl;
            inconsistencyFound = true; // farq mila
        }

        // dhuan ur raha par thand hai?
        if (currentState.zoneSmoke[z] > SMOKE_THRESHOLD && currentState.zoneTemps[z] < 30) {
            cout<<"  [MISMATCH] Zone "<<z<<": High smoke ("
                <<currentState.zoneSmoke[z]<<") but low temp ("
                <<currentState.zoneTemps[z]<<"C). Sensor error?"<<endl;
            inconsistencyFound = true; // yahan bhi masla hai
        }
        z++;
    }

    if (!inconsistencyFound) {
        cout<<"  >> No inconsistencies detected."<<endl;
    }
    return inconsistencyFound;
}

// agar gadbad ho toh theek karo wapis
// Time Complexity: O(z) - depends on detectInconsistency and rollback
void ExecControl::attemptRecovery() {
    printHeader("Attempting Automatic Recovery");

    if (detectInconsistency()) {
        // inconsistency mil gai tou piche bhago
        cout<<"  Inconsistency found! Initiating rollback..."<<endl;
        if (rollback()) {
            cout<<"  >> Recovery successful. Restored previous stable state."<<endl;
        } else {
            cout<<"  >> Recovery failed. No checkpoints available."<<endl; // peeche jane ki jaga nai
        }
    } else {
        // sab clear
        cout<<"  >> System is healthy. No recovery needed."<<endl;
    }
}
