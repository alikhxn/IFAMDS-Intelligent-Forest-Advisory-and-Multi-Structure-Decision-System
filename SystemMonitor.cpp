/*
Is file mein hum pooray system ki health aur speed check karte hain.
Dekhte hain ke kis module (hisse) pe zayada load hai aur kon sa slow chal
raha hai. Agar koi module rukawat (bottleneck) ban raha ho tou us pe se load
kam karte hain taake performance theek rahay. End pe aik report print hoti
hai jo btati hai ke system theek hai, warning mein hai ya emergency mein.
 */

#include "SystemMonitor.h"

// shuruwat mein sab theek thak set karna
SystemMonitor::SystemMonitor() {
  overallLatency = 0; // system bilkul fast ha start me
  overallLoad = 0;
  systemHealthy = true; // bimar nahi hai abhi
  warningCount = 0;
  emergencyCount = 0;
}

// module ke naam set kar rahe hain
// Time Complexity: O(m) where m = number of modules (constant MAX_MODULES)
void SystemMonitor::initializeModules() {
  const char *names[] = {"D1-EnvData",   "D2-EventMem", "D3-ExecCtrl",
                         "D4-TaskSched", "D5-Decision", "D6-Routing",
                         "D7-Indexing",  "D8-Monitor"};

  int i = 0;
  while (i < MAX_MODULES) {
    strcpy(modules[i].name, names[i]); // naam copy kiya
    modules[i].capacity = 100;         // har kisi ki cap 100 maan li
    modules[i].activeTasks = 0;        // abhi farigh hain
    modules[i].latency = 1.0;          // speed theek hai
    modules[i].load = 0;               // koi bojh nahi
    modules[i].isBottleneck = false;   // sab theek chal raha hai
    i++;
  }
  cout << "   System monitor active (" << MAX_MODULES << " modules)" << endl;
}

// kisi bhi module pe load update karna ho tou idhar se
// Time Complexity: O(1) - direct array access by index
void SystemMonitor::updateModuleLoad(int moduleId, int tasks, double latency) {
  if (moduleId < 0 || moduleId >= MAX_MODULES)
    return; // galat id p bhaga dia

  modules[moduleId].activeTasks = tasks; // kam barha diya
  modules[moduleId].latency = latency;
  modules[moduleId].load =
      (double)tasks / modules[moduleId].capacity; // load nikala
}

// puray system ka load dekhne k lie
// Time Complexity: O(m) where m = number of modules (constant MAX_MODULES)
void SystemMonitor::monitorSystemLoad() {
  printHeader("System Load Monitor");
  double totalLoad = 0;
  cout << "  Module         | Tasks | Capacity | Load   | Latency" << endl;
  cout << "  ---------------|-------|----------|--------|--------" << endl;

  int i = 0;
  while (i < MAX_MODULES) {
    // har module ka check karo
    modules[i].load = (double)modules[i].activeTasks / modules[i].capacity;
    totalLoad += modules[i].load;

    cout << "  " << modules[i].name << "   | " << modules[i].activeTasks
         << "     | " << modules[i].capacity << "       | "
         << (int)(modules[i].load * 100) << "%"
         << "    | " << modules[i].latency << "ms" << endl;
    i++;
  }

  overallLoad = totalLoad / MAX_MODULES; // average le li
  cout << "\n  Overall System Load: " << (int)(overallLoad * 100) << "%"
       << endl;
}

// latency note karne k lie kitna time laga
// Time Complexity: O(1) - constant time update
void SystemMonitor::trackExecutionTime(const char *operation, double timeMs) {
  cout << "  [LATENCY] " << operation << ": " << timeMs << " ms";

  if (timeMs > 5.0) {
    // 5 milisecond se uper matlab slow chal rha ha
    cout << " (SLOW!)";
    warningCount++; // warning de di
  }
  cout << endl;
  overallLatency =
      (overallLatency + timeMs) / 2.0; // purani aur nayi ka mixture
}

// masle wale hisse pakar rahay kahan system phas raha ha
// Time Complexity: O(m) where m = number of modules (constant MAX_MODULES)
void SystemMonitor::detectBottlenecks() {
  printHeader("Bottleneck Detection");
  bool found = false;

  double maxLoad = 0;
  int worstModule = -1; // sab se buray ki umeed nahi the

  int i = 0;
  while (i < MAX_MODULES) {
    modules[i].load = (double)modules[i].activeTasks / modules[i].capacity;
    if (modules[i].load > maxLoad) {
      maxLoad = modules[i].load; // ab tak ka sabse farigh
      worstModule = i;
    }
    if (modules[i].load > 0.8) {
      // 80% se uper load mtlb danger
      modules[i].isBottleneck = true;
      cout << "  [BOTTLENECK] " << modules[i].name << " is at "
           << (int)(modules[i].load * 100) << "% load!" << endl;
      found = true;
    } else {
      modules[i].isBottleneck = false; // yeh wala fit hai
    }
    i++;
  }

  if (!found) {
    cout << "  No bottlenecks detected." << endl;
  } else if (worstModule >= 0) {
    cout << "  >> Worst module: " << modules[worstModule].name << " ("
         << (int)(maxLoad * 100) << "% load)" << endl;
  }
}

// jahan masala mile wahan setting karke speed tez kro
// Time Complexity: O(m) where m = number of modules (constant MAX_MODULES)
void SystemMonitor::optimizePerformance() {
  printHeader("Performance Optimization");
  detectBottlenecks(); // pehle dhoondo kahan phansa

  int i = 0;
  while (i < MAX_MODULES) {
    if (modules[i].isBottleneck) {
      // load ghatana shuru karo
      cout << "  [OPTIMIZE] Reducing load on " << modules[i].name << "..."
           << endl;
      modules[i].activeTasks =
          modules[i].activeTasks * 3 / 4; // 25 percent tasks uda diye
      modules[i].latency =
          modules[i].latency * 0.8; // latency farz kro theek hogyi

      cout << "    New tasks: " << modules[i].activeTasks
           << " | New latency: " << modules[i].latency << "ms" << endl;
    }
    i++;
  }
  cout << "  >> Optimization complete." << endl;
}

// aakhir me doctor wali report
// Time Complexity: O(m) where m = number of modules (constant MAX_MODULES)
void SystemMonitor::viewSystemHealth() {
  printHeader("System Health Report");

  monitorSystemLoad();

  cout << "\n  --- Health Summary ---" << endl;
  cout << "  Overall Latency:  " << overallLatency << " ms" << endl;
  cout << "  Warnings:         " << warningCount << endl;
  cout << "  Emergencies:      " << emergencyCount << endl;

  if (overallLoad < 0.5 && warningCount < 3) {
    // thora bojh aur kam warnings matlab OK
    systemHealthy = true;
    cout << "  STATUS: HEALTHY (Normal operation)" << endl;
  } else if (overallLoad < 0.8) {
    // load thora zyada hogaya ha
    systemHealthy = true;
    cout << "  STATUS: WARNING (Elevated load)" << endl;
  } else {
    // bhens pani mein gai
    systemHealthy = false;
    cout << "  STATUS: EMERGENCY (System overloaded!)" << endl;
  }
}
