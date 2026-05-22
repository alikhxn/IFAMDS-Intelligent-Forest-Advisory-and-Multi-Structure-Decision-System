/*
IFAMDS — Department 5: Decision Intelligence Layer
File   : DecisionTree.h
Purpose: Tree-based decision making with 12 tree instances.
T1-T3:   Structural Trees (zone hierarchy, sub-zone,terrain classification)
T4-T6:   Resource Trees (water, fire control, equipment)
T7-T9:   Incident Trees (fire, wildlife, human activity)
T10-T12: Decision Trees (local, regional, global)

Time Complexities:
Insert:    O(log n) average, O(n) worst
Search:    O(log n) average
Traverse:  O(n)
Decision:  O(h) where h = tree height

 */

#ifndef DECISION_TREE_H
#define DECISION_TREE_H

#include "../core/types.h"

// NODE DEFINITIONS

// Generic tree node for all 12 trees
struct TreeNode {
    int    id;
    char   label[80];
    double value;           // Could be risk score, resource amount, etc.
    double threshold;       // Decision threshold
    int    zoneId;
    TreeNode* left;         // Left child (condition false / lower value)
    TreeNode* right;        // Right child (condition true / higher value)

    TreeNode() : id(0), value(0), threshold(0), zoneId(-1),
                 left(nullptr), right(nullptr) {
        strcpy(label, "Node");
    }

    TreeNode(int i, const char* lbl, double val, double thresh, int zone)
        : id(i), value(val), threshold(thresh), zoneId(zone),
          left(nullptr), right(nullptr) {
        strcpy(label, lbl);
    }
};

class DecisionTree {
private:
    //Structural Trees (T1-T3)
    TreeNode* zoneHierarchyRoot;       // T1: Forest > Zone > Sub-zone
    TreeNode* subZoneRoot;             // T2: Sub-zone decomposition
    TreeNode* terrainClassRoot;        // T3: Terrain by risk level

    //Resource Trees (T4-T6)
    TreeNode* waterResourceRoot;       // T4: Water source tracking
    TreeNode* fireControlRoot;         // T5: Fire response tools
    TreeNode* equipmentAllocRoot;      // T6: Equipment allocation by priority

    //Incident Trees (T7-T9)
    TreeNode* fireClassRoot;           // T7: Fire level classification
    TreeNode* wildlifeRoot;            // T8: Wildlife movement patterns
    TreeNode* humanActivityRoot;       // T9: Human intrusion detection

    //Decision Trees (T10-T12)
    TreeNode* localDecisionRoot;       // T10: Single zone decisions
    TreeNode* regionalEscalationRoot;  // T11: Multi-zone propagation
    TreeNode* globalEmergencyRoot;     // T12: Full system emergency

    int nodeCount;

public:
    DecisionTree();
    ~DecisionTree();

    //Tree Construction

    // Build all 12 trees with initial forest data
    void initializeAllTrees();

    // Insert into BST by value — O(log n) avg
    TreeNode* insertBST(TreeNode* root, int id, const char* label,
                        double value, double threshold, int zoneId);

    //Structural Trees (T1-T3)

    void buildZoneHierarchy();         // T1
    void buildSubZoneDecomposition();  // T2
    void buildTerrainClassification(); // T3
    void displayZoneHierarchy();

    //Resource Trees (T4-T6)

    void buildWaterResourceTree();     // T4
    void buildFireControlTree();       // T5
    void buildEquipmentAllocation();   // T6
    double checkWaterAvailability(int zoneId);
    void allocateFirefightingResources(int zoneId);

    //Incident Trees (T7-T9)

    void buildFireClassification();    // T7
    void buildWildlifeActivity();      // T8
    void buildHumanActivity();         // T9
    double classifyFireLevel(double temp, double smoke);

    //Decision Trees (T10-T12)

    void buildLocalDecisionTree();     // T10
    void buildRegionalEscalation();    // T11
    void buildGlobalEmergency();       // T12

    // Compute risk score using weighted formula:
    // Score = w1(Fire) + w2(Smoke) + w3(Temperature)
    double computeRiskScore(double fire, double smoke, double temp);

    // Zone-Level Decision — O(h)
    void makeZoneLevelDecision(int zoneId, double riskScore);

    // Regional Decision Processing
    void processRegionalDecision(double riskScores[], int zoneCount);

    // Global Emergency Decision
    void triggerGlobalEmergency(double riskScores[], int zoneCount);

    // Execute final action
    void executeFinalAction(int zoneId, double riskScore);

    //Traaversals

    void inorderTraversal(TreeNode* root);
    void preorderTraversal(TreeNode* root);
    void postorderTraversal(TreeNode* root);

    //Utility

    TreeNode* search(TreeNode* root, double value);
    int getHeight(TreeNode* root);
    void destroyTree(TreeNode* root);

    // Getters for roots (if needed by other departments)
    TreeNode* getLocalDecisionRoot()  { return localDecisionRoot; }
    TreeNode* getGlobalEmergencyRoot() { return globalEmergencyRoot; }
};

#endif // DECISION_TREE_H
