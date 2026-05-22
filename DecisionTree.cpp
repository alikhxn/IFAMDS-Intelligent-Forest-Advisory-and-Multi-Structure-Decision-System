/*
Is file mein sab decision trees (12 k qareeb) ki logic hai.
Hum trees (BST) use karte hain zones, resources, aur emergencies ko classify karne ke liye.
Agar risk barh jaye to local se regional aur regional se global emergency tak baat chali jati hai.
Tree mein data insert, search aur traverse (inorder, preorder, postorder) karne ke methods hain.
Aakhir mein risk score nikal kar action decide hota hai.
 */

#include "DecisionTree.h"

// constructor me saray trees ke root ko null kia hai
DecisionTree::DecisionTree() {
    zoneHierarchyRoot = nullptr;
    subZoneRoot = nullptr;
    terrainClassRoot = nullptr;
    waterResourceRoot = nullptr;
    fireControlRoot = nullptr;
    equipmentAllocRoot = nullptr;
    fireClassRoot = nullptr;
    wildlifeRoot = nullptr;
    humanActivityRoot = nullptr;
    localDecisionRoot = nullptr;
    regionalEscalationRoot = nullptr;
    globalEmergencyRoot = nullptr;
    nodeCount = 0; // abhi tak koi node nai hai
}

// destructor me sab trees ura dene hain
DecisionTree::~DecisionTree() {
    destroyTree(zoneHierarchyRoot);
    destroyTree(subZoneRoot);
    destroyTree(terrainClassRoot);
    destroyTree(waterResourceRoot);
    destroyTree(fireControlRoot);
    destroyTree(equipmentAllocRoot);
    destroyTree(fireClassRoot);
    destroyTree(wildlifeRoot);
    destroyTree(humanActivityRoot);
    destroyTree(localDecisionRoot);
    destroyTree(regionalEscalationRoot);
    destroyTree(globalEmergencyRoot);
}

// node insert karna hai BST mein value ke hisab se
// Time Complexity: O(h) where h = tree height. Balanced: O(log n), Skewed: O(n)
TreeNode* DecisionTree::insertBST(TreeNode* root, int id, const char* label, double value, double threshold, int zoneId) {
    if (root == nullptr) {
        // base case: khali jagah mil gayi
        TreeNode* newNode = new TreeNode(id, label, value, threshold, zoneId);
        nodeCount++;
        return newNode;
    }

    // left ya right jao value k hisab se
    if (value < root->value) {
        root->left = insertBST(root->left, id, label, value, threshold, zoneId);
    } else {
        root->right = insertBST(root->right, id, label, value, threshold, zoneId);
    }
    return root; // root wapis
}

// STRUCTURAL TREES

// pehla tree: forest ke andar zones ko divide karna
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildZoneHierarchy() {
    cout<<"\n  Building T1: Zone Hierarchy Tree"<<endl;
    zoneHierarchyRoot = insertBST(zoneHierarchyRoot, 1, "Forest-Root", 5.0, 0, -1);
    zoneHierarchyRoot = insertBST(zoneHierarchyRoot, 2, "Zone-North", 2.0, 0, 0);
    zoneHierarchyRoot = insertBST(zoneHierarchyRoot, 3, "Zone-South", 8.0, 0, 1);
    zoneHierarchyRoot = insertBST(zoneHierarchyRoot, 4, "Zone-East", 1.0, 0, 2);
    zoneHierarchyRoot = insertBST(zoneHierarchyRoot, 5, "Zone-West", 9.0, 0, 3);
    zoneHierarchyRoot = insertBST(zoneHierarchyRoot, 6, "Zone-Central", 6.0, 0, 4);
    cout << "   Zone hierarchy ready (6 nodes)" << endl;
}

// dusra tree: aik zone k mazeed hisse karna
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildSubZoneDecomposition() {
    cout<<"\n  Building T2: Sub-Zone Decomposition Tree"<<endl;
    subZoneRoot = insertBST(subZoneRoot, 1, "Zone-A", 5.0, 0, 0);
    subZoneRoot = insertBST(subZoneRoot, 2, "Zone-A-North", 3.0, 0, 0);
    subZoneRoot = insertBST(subZoneRoot, 3, "Zone-A-South", 7.0, 0, 0);
    subZoneRoot = insertBST(subZoneRoot, 4, "Zone-A-East", 2.0, 0, 0);
    subZoneRoot = insertBST(subZoneRoot, 5, "Zone-A-West", 8.0, 0, 0);
    cout << "   Sub-zone map created" << endl;
}

// tesra tree: zameen kis tarah ki hai us pe risk nikalna
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildTerrainClassification() {
    cout<<"\n  Building T3: Terrain Classification Tree"<<endl;
    terrainClassRoot = insertBST(terrainClassRoot, 1, "Medium-Risk", 0.5, 0.6, -1);
    terrainClassRoot = insertBST(terrainClassRoot, 2, "Low-Risk", 0.2, 0.6, -1);
    terrainClassRoot = insertBST(terrainClassRoot, 3, "High-Risk", 0.8, 0.6, -1);
    terrainClassRoot = insertBST(terrainClassRoot, 4, "Very-Low", 0.1, 0.6, -1);
    terrainClassRoot = insertBST(terrainClassRoot, 5, "Critical", 0.95, 0.6, -1);
    cout << "   Terrain analysis done" << endl;
}

// hierarchy ko dikhana hai
void DecisionTree::displayZoneHierarchy() {
    printHeader("T1: Zone Hierarchy (Inorder)");
    inorderTraversal(zoneHierarchyRoot);
    cout << endl;
}

// RESOURCE TREES

// chotha tree: pani kahan se mile ga
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildWaterResourceTree() {
    cout<<"\n  Building T4: Water Resource Tree"<<endl;
    waterResourceRoot = insertBST(waterResourceRoot, 1, "Central-Reservoir", 500.0, 100.0, -1);
    waterResourceRoot = insertBST(waterResourceRoot, 2, "North-Lake", 200.0, 100.0, 0);
    waterResourceRoot = insertBST(waterResourceRoot, 3, "South-River", 800.0, 100.0, 1);
    waterResourceRoot = insertBST(waterResourceRoot, 4, "East-Well", 100.0, 100.0, 2);
    waterResourceRoot = insertBST(waterResourceRoot, 5, "West-Spring", 650.0, 100.0, 3);
    cout << "   Water sources mapped" << endl;
}

// panchwa tree: aag bujhane wali gaariyan kahan hain
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildFireControlTree() {
    cout<<"\n  Building T5: Fire Control Resource Tree"<<endl;
    fireControlRoot = insertBST(fireControlRoot, 1, "Central-Station", 5.0, 0, -1);
    fireControlRoot = insertBST(fireControlRoot, 2, "North-Unit", 3.0, 0, 0);
    fireControlRoot = insertBST(fireControlRoot, 3, "South-Unit", 7.0, 0, 1);
    fireControlRoot = insertBST(fireControlRoot, 4, "East-Unit", 2.0, 0, 2);
    fireControlRoot = insertBST(fireControlRoot, 5, "West-Unit", 8.0, 0, 3);
    cout << "   Fire units positioned" << endl;
}

// chata tree: zarurat k hisab se saman dena
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildEquipmentAllocation() {
    cout<<"\n  Building T6: Equipment Allocation Tree"<<endl;
    equipmentAllocRoot = insertBST(equipmentAllocRoot, 1, "Priority-Medium", 0.5, 0.6, -1);
    equipmentAllocRoot = insertBST(equipmentAllocRoot, 2, "Priority-Low", 0.2, 0.6, -1);
    equipmentAllocRoot = insertBST(equipmentAllocRoot, 3, "Priority-High", 0.8, 0.6, -1);
    equipmentAllocRoot = insertBST(equipmentAllocRoot, 4, "Priority-Critical", 0.95, 0.6, -1);
    cout << "   Equipment priority set" << endl;
}

// check kro paani hai ya nahi
double DecisionTree::checkWaterAvailability(int zoneId) {
    TreeNode* node = search(waterResourceRoot, (double)zoneId); // search maara
    if (node) {
        // mil gya toh hisab lagao
        double availability = node->value / node->threshold;
        cout << "  [WATER] Zone " << zoneId << ": Available=" << node->value
             << "L | Required=" << node->threshold
             << "L | Ratio=" << availability << endl;
        return availability;
    }
    cout << "  [WATER] No data found for zone " << zoneId << endl;
    return 0; // pani nai hai
}

// madad bhejne wala function
void DecisionTree::allocateFirefightingResources(int zoneId) {
    printHeader("Allocating Firefighting Resources");
    cout << "  Zone " << zoneId << " requesting resources..." << endl;

    if (fireControlRoot) {
        cout << "  [ALLOCATED] Dispatching nearest fire control unit to Zone " << zoneId << endl;
    }
    if (waterResourceRoot) {
        checkWaterAvailability(zoneId); // pani ka bhi bandobast dekha
    }
    cout << "  >> Resource allocation complete." << endl;
}

// INCIDENT TREES

// saatwa tree: aag kis level ki hai
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildFireClassification() {
    cout<<"\n  Building T7: Fire Classification Tree"<<endl;
    fireClassRoot = insertBST(fireClassRoot, 1, "Medium-Fire", 0.5, 0.6, -1);
    fireClassRoot = insertBST(fireClassRoot, 2, "No-Fire", 0.1, 0.6, -1);
    fireClassRoot = insertBST(fireClassRoot, 3, "Minor-Fire", 0.3, 0.6, -1);
    fireClassRoot = insertBST(fireClassRoot, 4, "Major-Fire", 0.8, 0.6, -1);
    fireClassRoot = insertBST(fireClassRoot, 5, "Critical-Fire", 0.95, 0.6, -1);
    cout << "   Fire levels defined" << endl;
}

// aathwa tree: janwar kya kar rahe hain
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildWildlifeActivity() {
    cout<<"\n  Building T8: Wildlife Activity Tree"<<endl;
    wildlifeRoot = insertBST(wildlifeRoot, 1, "Normal-Activity", 0.5, 0.7, -1);
    wildlifeRoot = insertBST(wildlifeRoot, 2, "Low-Activity", 0.2, 0.7, -1);
    wildlifeRoot = insertBST(wildlifeRoot, 3, "High-Activity", 0.8, 0.7, -1);
    wildlifeRoot = insertBST(wildlifeRoot, 4, "Flight-Pattern", 0.9, 0.7, -1);
    cout << "   Wildlife tracker active" << endl;
}

// nawa tree: insano ki harqatien
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildHumanActivity() {
    cout<<"\n  Building T9: Human Activity Tree"<<endl;
    humanActivityRoot = insertBST(humanActivityRoot, 1, "No-Human", 0.0, 0.5, -1);
    humanActivityRoot = insertBST(humanActivityRoot, 2, "Low-Presence", 0.3, 0.5, -1);
    humanActivityRoot = insertBST(humanActivityRoot, 3, "High-Presence", 0.7, 0.5, -1);
    humanActivityRoot = insertBST(humanActivityRoot, 4, "Intrusion", 0.9, 0.5, -1);
    cout << "   Human presence monitor on" << endl;
}

// mathematical formule se aag ka level nikalna
// Time Complexity: O(1) - constant time mathematical computation
double DecisionTree::classifyFireLevel(double temp, double smoke) {
    double alpha = 0.6;
    double beta = 0.4;
    double tempNorm = temp / 100.0;    // percentage banai
    double smokeNorm = smoke / 100.0;
    
    // total danger level
    double fireLevel = alpha * tempNorm + beta * smokeNorm;

    cout << "  [FIRE LEVEL] Temp=" << temp << " Smoke=" << smoke << " => Level=" << fireLevel;

    // range ke hisab se bata do
    if (fireLevel < 0.3) {
        cout << " (No significant fire)" << endl;
    } else if (fireLevel < 0.5) {
        cout << " (Minor fire)" << endl;
    } else if (fireLevel < 0.7) {
        cout << " (Medium fire)" << endl;
    } else if (fireLevel < 0.9) {
        cout << " (Major fire)" << endl;
    } else {
        cout << " (CRITICAL FIRE!)" << endl;
    }

    return fireLevel;
}

// DECISION TREES

// daswa tree: aik ilaqay ka faisla
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildLocalDecisionTree() {
    cout<<"\n  Building T10: Local Decision Tree"<<endl;
    localDecisionRoot = insertBST(localDecisionRoot, 1, "Evaluate", 0.5, RISK_THRESHOLD, -1);
    localDecisionRoot = insertBST(localDecisionRoot, 2, "Safe-Response", 0.2, RISK_THRESHOLD, -1);
    localDecisionRoot = insertBST(localDecisionRoot, 3, "Active-Response", 0.8, RISK_THRESHOLD, -1);
    cout << "   Local decisions configured" << endl;
}

// gyarwa tree: puray shehar (region) pe masla phel gaya
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildRegionalEscalation() {
    cout<<"\n  Building T11: Regional Escalation Tree"<<endl;
    regionalEscalationRoot = insertBST(regionalEscalationRoot, 1, "Check-Spread", 0.5, FIRE_SPREAD_RATE, -1);
    regionalEscalationRoot = insertBST(regionalEscalationRoot, 2, "Contained", 0.3, FIRE_SPREAD_RATE, -1);
    regionalEscalationRoot = insertBST(regionalEscalationRoot, 3, "Spreading", 0.7, FIRE_SPREAD_RATE, -1);
    regionalEscalationRoot = insertBST(regionalEscalationRoot, 4, "Rapid-Spread", 0.9, FIRE_SPREAD_RATE, -1);
    cout << "   Regional alerts ready" << endl;
}

// barhwa tree: sab jaga aag hi aag (global emergency)
// Time Complexity: O(n log n) - n insertions into BST, each O(log n) average
void DecisionTree::buildGlobalEmergency() {
    cout<<"\n  Building T12: Global Emergency Tree"<<endl;
    globalEmergencyRoot = insertBST(globalEmergencyRoot, 1, "Global-Check", 0.5, RISK_THRESHOLD, -1);
    globalEmergencyRoot = insertBST(globalEmergencyRoot, 2, "Stable", 0.2, RISK_THRESHOLD, -1);
    globalEmergencyRoot = insertBST(globalEmergencyRoot, 3, "Multi-Zone-Alert", 0.7, RISK_THRESHOLD, -1);
    globalEmergencyRoot = insertBST(globalEmergencyRoot, 4, "Full-Emergency", 0.95, RISK_THRESHOLD, -1);
    cout << "   Emergency protocols set" << endl;
}

// RISK COMPUTATION

// w1, w2, w3 ke hisab se overall risk calculate hota hai
// Time Complexity: O(1) - constant time weighted calculation
double DecisionTree::computeRiskScore(double fire, double smoke, double temp) {
    double w1 = 0.4;   // fire pe zayada focus
    double w2 = 0.3;   // smoke ko thora kam
    double w3 = 0.3;   // temp ko bhi bara bar

    double score = w1 * fire + w2 * (smoke / 100.0) + w3 * (temp / 100.0);

    cout << "  [RISK SCORE] Fire=" << fire << " Smoke=" << smoke
         << " Temp=" << temp << " => Score=" << score << endl;
    return score;
}

// aik zone pe kya faisla lena hai
// Time Complexity: O(1) - constant time comparison and decision
void DecisionTree::makeZoneLevelDecision(int zoneId, double riskScore) {
    printHeader("T10: Zone-Level Decision");
    cout << "  Zone " << zoneId << " | Risk Score: " << riskScore << endl;

    if (riskScore > RISK_THRESHOLD) {
        // khatra hai action lo
        cout << "  >> DECISION: Activate Local Response!" << endl;
        cout << "  >> Dispatching resources to Zone " << zoneId << "..." << endl;
    } else {
        // chill mahol hai
        cout << "  >> DECISION: Zone is safe. Continue monitoring." << endl;
    }
}

// kai zones me aag ho tou yeh chalay ga
// Time Complexity: O(z) where z = number of zones (constant MAX_ZONES)
void DecisionTree::processRegionalDecision(double riskScores[], int zoneCount) {
    printHeader("T11: Regional Decision Processing");
    int highRiskZones = 0;

    int z = 0;
    while (z < zoneCount) {
        if (riskScores[z] > RISK_THRESHOLD) {
            highRiskZones++; // ginti barhai
            cout << "  Zone " << z << ": Risk=" << riskScores[z] << " => HIGH RISK" << endl;
        }
        z++;
    }

    if (highRiskZones > 1) {
        cout << "  >> DECISION: Regional escalation! " << highRiskZones
             << " zones at risk. Fire may be spreading!" << endl;
    } else if (highRiskZones == 1) {
        cout << "  >> DECISION: Isolated incident. Local response sufficient." << endl;
    } else {
        cout << "  >> DECISION: All zones safe." << endl;
    }
}

// jab halaat control se bahir hon
// Time Complexity: O(z) where z = number of zones (constant MAX_ZONES)
void DecisionTree::triggerGlobalEmergency(double riskScores[], int zoneCount) {
    printHeader("T12: Global Emergency Decision");
    double sumRisk = 0;
    
    int z = 0;
    while (z < zoneCount) {
        sumRisk += riskScores[z]; // total kiya saray risks ko
        z++;
    }

    double avgRisk = sumRisk / zoneCount; // average nikal liya
    cout << "  Average system risk: " << avgRisk << endl;

    if (avgRisk > RISK_THRESHOLD) {
        // bhago bhai
        cout << "  !! GLOBAL ALERT TRIGGERED !!" << endl;
        cout << "  >> All zones entering emergency protocol." << endl;
        cout << "  >> Evacuation procedures initiated." << endl;
    } else {
        // sab theek
        cout << "  >> System within normal parameters." << endl;
    }
}

// aakhri kam jo actual me huga
// Time Complexity: O(1) - constant time decision and output
void DecisionTree::executeFinalAction(int zoneId, double riskScore) {
    printHeader("Executing Final Action");
    cout << "  Zone " << zoneId << " | Risk: " << riskScore << endl;

    if (riskScore >= 0.9) {
        cout << "  >> ACTION: FULL EVACUATION + AERIAL RESPONSE" << endl;
    } else if (riskScore >= 0.7) {
        cout << "  >> ACTION: Ground team deployment + water bombing" << endl;
    } else if (riskScore >= 0.5) {
        cout << "  >> ACTION: Increased surveillance + standby teams" << endl;
    } else if (riskScore >= 0.3) {
        cout << "  >> ACTION: Enhanced monitoring" << endl;
    } else {
        cout << "  >> ACTION: Continue normal operations" << endl;
    }
}

// aik call me saray 12 trees ban jayengy
// Time Complexity: O(N log N) where N = total nodes across all 12 trees
void DecisionTree::initializeAllTrees() {
    buildZoneHierarchy();          // T1
    buildSubZoneDecomposition();   // T2
    buildTerrainClassification();  // T3
    buildWaterResourceTree();      // T4
    buildFireControlTree();        // T5
    buildEquipmentAllocation();    // T6
    buildFireClassification();     // T7
    buildWildlifeActivity();       // T8
    buildHumanActivity();          // T9
    buildLocalDecisionTree();      // T10
    buildRegionalEscalation();     // T11
    buildGlobalEmergency();        // T12
    cout<<"\n   12 decision trees ready ("<<nodeCount<<" nodes)"<<endl;
}

// TRAVERSALS

// pehle left phir root phir right
// Time Complexity: O(n) - visits every node exactly once
// Space Complexity: O(h) for recursion stack
void DecisionTree::inorderTraversal(TreeNode* root) {
    if (!root) {
        return; // base case
    }
    inorderTraversal(root->left);
    cout << "  [" << root->id << "] " << root->label << " (value=" << root->value << ")" << endl;
    inorderTraversal(root->right);
}

// pehle root phir bache
// Time Complexity: O(n) - visits every node exactly once
// Space Complexity: O(h) for recursion stack
void DecisionTree::preorderTraversal(TreeNode* root) {
    if (!root) {
        return;
    }
    cout << "  [" << root->id << "] " << root->label << " (value=" << root->value << ")" << endl;
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

// pehle bache phir root
// Time Complexity: O(n) - visits every node exactly once
// Space Complexity: O(h) for recursion stack
void DecisionTree::postorderTraversal(TreeNode* root) {
    if (!root) {
        return;
    }
    postorderTraversal(root->left);
    postorderTraversal(root->right);
    cout << "  [" << root->id << "] " << root->label << " (value=" << root->value << ")" << endl;
}

// UTILITY

// tree me kuch dhundhna ho tou
// Time Complexity: O(h) where h = tree height. Balanced: O(log n), Skewed: O(n)
TreeNode* DecisionTree::search(TreeNode* root, double value) {
    if (!root) {
        return nullptr; // nai mila
    }
    if (abs(root->value - value) < 0.001) {
        return root; // mil gaya bilkul exact
    }
    if (value < root->value) {
        return search(root->left, value); // chota hai to left
    }
    return search(root->right, value); // bara hai to right
}

// tree kitna lamba hai
// Time Complexity: O(n) - must visit all nodes to find max height
// Space Complexity: O(h) for recursion stack
int DecisionTree::getHeight(TreeNode* root) {
    if (!root) {
        return 0; // khali tree zero height
    }
    int leftH = getHeight(root->left);
    int rightH = getHeight(root->right);
    
    // ternary operator replace kardia if-else se
    if (leftH > rightH) {
        return 1 + leftH;
    } else {
        return 1 + rightH;
    }
}

// sara memory khali krna tree ka
// Time Complexity: O(n) - visits every node to delete
// Space Complexity: O(h) for recursion stack
void DecisionTree::destroyTree(TreeNode* root) {
    if (!root) {
        return;
    }
    destroyTree(root->left); // left wali tehni kaat di
    destroyTree(root->right); // right bhi gaya
    delete root; // asan lafzon me khtam
}
