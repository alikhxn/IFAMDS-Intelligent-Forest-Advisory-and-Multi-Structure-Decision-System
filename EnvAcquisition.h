/*
Department 1: Environmental Data Acquisition
File:EnvAcquisition.h
Purpose: Array-based processing layer.
Implements static baseline (A1), dynamic sensor stream (A2), static forest grid (A3), and dynamic terrain expansion (A4).

  Data Structures Used: 1D Arrays, 2D Arrays
   Time Complexities:
      Ingestion: O(1) per reading
     Interpolation: O(1) per missing cell
      Boundary Check:O(n) across grid
     Anomaly Filter: O(n) across stream */

#ifndef ENV_ACQUISITION_H
#define ENV_ACQUISITION_H

#include "../core/types.h"

class EnvAcquisition {
private:
    //A1: Static Environmental Baseline Array 
    // Fixed reference values representing "normal" conditions.
    
    double baselineTemp[MAX_ZONES];
    double baselineHumidity[MAX_ZONES];
    double baselineSmoke[MAX_ZONES];

    // A2: Dynamic Sensor Stream Array
    // Live sensor readings that update during runtime.
    double dynamicTemp[MAX_ZONES][MAX_TIME_SERIES];
    double dynamicHumidity[MAX_ZONES][MAX_TIME_SERIES];
    double dynamicSmoke[MAX_ZONES][MAX_TIME_SERIES];
    int readingCount[MAX_ZONES]; // How many readings per zone

    // A3: Static Forest Grid Matrix (2D)
    // Each cell = one forest zone's base temperature
    double forestGrid[GRID_ROWS][GRID_COLS];

    // A4: Dynamic Terrain Expansion Matrix
    // Updated grid reflecting current real-time conditions
    double terrainGrid[GRID_ROWS][GRID_COLS];
    bool sensorActive[GRID_ROWS][GRID_COLS]; // Tracks if sensor works

    int totalZones;

public:
    EnvAcquisition();

    // Initialization
    void initializeBaseline();           
    // Set A1 with normal values
    void initializeForestGrid();         
    // Set A3 with default grid

    // A2 Operations: Environmental Data Ingestion
    // O(1)
    void ingestSensorData(int zoneId, double temp, double humidity, double smoke);

    // Spatial Interpolation
    // O(1)
    double interpolateMissing(int row, int col);

    // Boundary Detection
    // O(n)
    void detectBoundaries();

    // Threshold-Based Anomaly Filtering
    // O(n)
    void filterAnomalies(int zoneId);

    // Comparison with Baseline
    // O(n)
    void compareWithBaseline(int zoneId);

    // Display Functions
    void display1DTimeSeries(int zoneId);    
    void display2DForestGrid();              
    void displayZoneConditions(int zoneId);  

    void displayAllZonesSummary();

    // Noise Validation
    // O(n)
    void validateAndFilterNoise(int zoneId);

    // Getters for other departments
    double getCurrentTemp(int zoneId);
    double getCurrentHumidity(int zoneId);
    double getCurrentSmoke(int zoneId);
    int getReadingCount(int zoneId);
    double getGridValue(int row, int col);
    void setSensorFailed(int row, int col);
};

#endif // ENV_ACQUISITION_H
