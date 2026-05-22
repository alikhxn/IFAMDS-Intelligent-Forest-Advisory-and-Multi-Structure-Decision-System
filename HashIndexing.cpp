/*
Yahan hum hash table bna rahe hain taake zone ka data jaldi se nikal sakein.
Hash function zone ki id se index banata hai.
Agar same index pe do zones aa jayen tou chaining (linked list) se collision handle hoti hai.
Sath mein ek chota sa cache bhi rakha hai taake jo zone bar bar pucha jaye wo aur jaldi mil jaye.
*/

#include "HashIndexing.h"

// start mein sab set kar rahe
HashIndexing::HashIndexing() {
    totalEntries = 0; // abhi kuch ni
    cacheSize = 0;
    
    int i = 0;
    while (i < HASH_TABLE_SIZE) {
        collisionChains[i] = nullptr; // chain khali kardi
        i++;
    }
}

// memory wapis karni hai system ko
HashIndexing::~HashIndexing() {
    int i = 0;
    while (i < HASH_TABLE_SIZE) {
        ChainNode* curr = collisionChains[i];
        for(; curr != nullptr; ) { // while ki jaga for
            ChainNode* t = curr;
            curr = curr->next;
            delete t; // node uraya
        }
        i++;
    }
}

// desi sa hash function
// Time Complexity: O(1) - single modulo operation
int HashIndexing::hashFunction(int key) {
    return key % HASH_TABLE_SIZE; // baqi nikal liya
}

// naya data hash map me dalna
// Time Complexity: O(1) average, O(n) worst case (collision chain traversal)
void HashIndexing::insertData(int zoneId, double temp, double smoke, double humidity) {
    int index = hashFunction(zoneId); // pata chala kahan jana hai

    HashEntry entry;
    entry.key = zoneId;
    entry.temperature = temp;
    entry.smokeLevel = smoke;
    entry.humidity = humidity;
    entry.occupied = true; // haan bhai agaya
    entry.accessCount = 0;

    if (!primaryTable[index].occupied) {
        // jaga khali thi direct ghus gaye
        primaryTable[index] = entry;
        totalEntries++;
        cout << "  [H1-INSERT] Zone " << zoneId << " -> Index " << index << endl;
    } else if (primaryTable[index].key == zoneId) {
        // apna hi banda pehle se hai, update maro
        primaryTable[index] = entry;
        cout << "  [H1-UPDATE] Zone " << zoneId << " at Index " << index << endl;
    } else {
        // koi aur betha hai... laraai (collision)!
        cout << "  [H2-COLLISION] Zone " << zoneId << " collides at Index " << index
             << " with Zone " << primaryTable[index].key << endl;
        handleCollision(index, entry); // chain banao
    }
}

// takrao ka hal
// Time Complexity: O(k) where k = chain length at this index
void HashIndexing::handleCollision(int index, HashEntry entry) {
    ChainNode* newNode = new ChainNode(entry);

    // check maro chain me pehle se to nai aya
    ChainNode* curr = collisionChains[index];
    for(; curr != nullptr; ) { // while change karke
        if (curr->data.key == entry.key) {
            curr->data = entry; // nayi value di
            cout << "  [H2-UPDATE] Zone " << entry.key << " updated in chain." << endl;
            delete newNode; // iski zarurat nai rahi
            return;
        }
        curr = curr->next;
    }

    // agay shamil kardo
    newNode->next = collisionChains[index];
    collisionChains[index] = newNode;
    totalEntries++;
    cout << "  [H2-CHAIN] Zone " << entry.key << " added to chain at Index " << index << endl;
}

// record nikalne ke lie
// Time Complexity: O(1) average, O(n) worst case (must traverse chain)
HashEntry HashIndexing::retrieveData(int zoneId) {
    int index = hashFunction(zoneId);

    // main table me dhunda pehle
    if (primaryTable[index].occupied && primaryTable[index].key == zoneId) {
        primaryTable[index].accessCount++; // ginti barhai
        cout << "  [H1-RETRIEVE] Zone " << zoneId << " found at Index " << index
             << " (access #" << primaryTable[index].accessCount << ")" << endl;
        updateCache(zoneId); // cache me daldo
        return primaryTable[index];
    }

    // udhar nai mila to chain me check kiya
    ChainNode* curr = collisionChains[index];
    for(; curr != nullptr; ) {
        if (curr->data.key == zoneId) {
            curr->data.accessCount++; // bar bar access horaha
            cout << "  [H2-RETRIEVE] Zone " << zoneId << " found in chain at Index " << index << endl;
            updateCache(zoneId);
            return curr->data; // mil gaya
        }
        curr = curr->next;
    }

    // kidr gya bhai
    cout << "  [MISS] Zone " << zoneId << " not found in hash table." << endl;
    return HashEntry(); // khali hath
}

// choti memory jisme jaldi saman mil jata hai
// Time Complexity: O(m) where m = cache size (linear search)
void HashIndexing::updateCache(int zoneId) {
    int index = hashFunction(zoneId);
    HashEntry entry;

    if (primaryTable[index].key == zoneId) {
        entry = primaryTable[index]; // mila primary me
    } else {
        ChainNode* curr = collisionChains[index];
        for(; curr != nullptr; ) {
            if (curr->data.key == zoneId) { 
                entry = curr->data; // chain me mil gya
                break; 
            }
            curr = curr->next;
        }
    }
    if (!entry.occupied) {
        return; // kux mila hi nai
    }

    // dekho cache me toh nai
    int i = 0;
    while (i < cacheSize) {
        if (cache[i].key == zoneId) {
            cache[i] = entry; // update mardo
            return;
        }
        i++;
    }

    // cache me jaga hai to rakho
    if (cacheSize < MAX_ZONES) {
        cache[cacheSize++] = entry;
    } else {
        // kam access hone wale ko nikalo
        int minIdx = 0;
        int k = 1;
        while (k < cacheSize) {
            if (cache[k].accessCount < cache[minIdx].accessCount) {
                minIdx = k;
            }
            k++;
        }
        cache[minIdx] = entry; // bahir phenk diya usko
    }
}

// table dekho kya halat hai
// Time Complexity: O(t) where t = hash table size (constant HASH_TABLE_SIZE)
void HashIndexing::displayPrimaryTable() {
    printHeader("H1: Primary Index Table");
    cout << "  Index | Zone | Temp    | Smoke   | Humidity | Accesses" << endl;
    cout << "  ------|------|---------|---------|----------|--------" << endl;
    
    int i = 0;
    while (i < HASH_TABLE_SIZE) {
        if (primaryTable[i].occupied) {
            // value pari ha tou display maara
            cout << "  " << i << "     | " << primaryTable[i].key
                 << "    | " << primaryTable[i].temperature
                 << "C  | " << primaryTable[i].smokeLevel
                 << "    | " << primaryTable[i].humidity
                 << "%    | " << primaryTable[i].accessCount << endl;
        }
        i++;
    }
}

// collision wale kon hen
// Time Complexity: O(t + c) where t = table size, c = total chain nodes
void HashIndexing::displayCollisionChains() {
    printHeader("H2: Collision Chains");
    bool found = false;
    
    int i = 0;
    while (i < HASH_TABLE_SIZE) {
        if (collisionChains[i]) {
            found = true;
            cout << "  Index " << i << ": ";
            ChainNode* curr = collisionChains[i];
            
            for(; curr != nullptr; ) { // for loop se
                cout << "[Zone " << curr->data.key << " T=" << curr->data.temperature << "] -> ";
                curr = curr->next;
            }
            cout << "NULL" << endl;
        }
        i++;
    }
    if (!found) {
        cout << "  (no collisions)" << endl;
    }
}

// cache kitna aur kia hai
// Time Complexity: O(m) where m = cache size (constant MAX_ZONES)
void HashIndexing::displayCache() {
    printHeader("H3: Fast Retrieval Cache");
    if (cacheSize == 0) { 
        cout << "  (empty cache)" << endl; 
        return; 
    }
    
    int i = 0;
    while (i < cacheSize) {
        cout << "  [" << i << "] Zone " << cache[i].key
             << " | Temp=" << cache[i].temperature
             << " | Accesses=" << cache[i].accessCount << endl;
        i++;
    }
}

// sari cheezain ek bar me dikhana
// Time Complexity: O(t + c + m) - combination of all display operations
void HashIndexing::displayFullTable() {
    displayPrimaryTable();
    displayCollisionChains();
    displayCache();
}
