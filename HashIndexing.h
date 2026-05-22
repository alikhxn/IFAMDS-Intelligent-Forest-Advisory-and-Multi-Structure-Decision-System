/*
IFAMDS — Department 7: Hash-Based Indexing Layer
File   : HashIndexing.h
Purpose: H1: Primary Index Table, H2: Collision Handling,
H3: Fast Retrieval Cache.
Hash Function: Index = Key mod TableSize
Collision: Separate chaining (linked list).

Time Complexities:
Insert:   O(1) average
Retrieve:  O(1) average
Collision: O(k) where k = chain length
 */

#ifndef HASH_INDEXING_H
#define HASH_INDEXING_H

#include "../core/types.h"

// Chain node for collision handling (H2)
struct ChainNode {
    HashEntry data;
    ChainNode* next;
    ChainNode() : next(nullptr) {}
    ChainNode(HashEntry e) : data(e), next(nullptr) {}
};

class HashIndexing {
private:
    // H1: Primary Index Table
    HashEntry primaryTable[HASH_TABLE_SIZE];

    // H2: Collision chains (separate chaining)
    ChainNode* collisionChains[HASH_TABLE_SIZE];

    // H3: Cache — stores most frequently accessed entries
    HashEntry cache[MAX_ZONES];
    int cacheSize;

    int totalEntries;

    // Hash function: key mod tableSize
    int hashFunction(int key);

public:
    HashIndexing();
    ~HashIndexing();

    // H1: Insert data — O(1) average
    void insertData(int zoneId, double temp, double smoke, double humidity);

    // H1 + H2: Retrieve data — O(1) average
    HashEntry retrieveData(int zoneId);

    // H2: Handle collision explicitly
    void handleCollision(int index, HashEntry entry);

    // H3: Update cache with frequently accessed
    void updateCache(int zoneId);

    // Display H1 primary table
    void displayPrimaryTable();

    // Display H2 collision chains
    void displayCollisionChains();

    // Display H3 cache
    void displayCache();

    // Display full index table (Menu 8.5)
    void displayFullTable();

    int getTotalEntries() { return totalEntries; }
};

#endif
