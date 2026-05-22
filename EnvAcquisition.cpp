/*
Is file mein hum environment data acquire kar rahe hain, matlab sensors se temperature humidity aur smoke ki readings le rahe hain. Pehle baseline set hoti hai jo normal conditions dikhati hai phir naye sensor data ko array mein daalte hain.
Agar koi sensor toot jaye ya data miss ho toh usko interpolate kar ke fill karte hain aas pass ke sensors se.
Boundary detect karte hain ke kahan achanak changes aaye hain, aur anomalies bhi filter out karte hain taake fire ka pata lag sake. Agar reading mein noise ho ya bohot achanak farq aye to purani reading wapis rakh dete hain.
*/

#include "EnvAcquisition.h"

// constructor yahan start ho raha hai variables ko zero karne ke liye
EnvAcquisition::EnvAcquisition() {
    totalZones = MAX_ZONES; // total zones set kardi max pe

    // sab arrays ko shuru mein zero karna zaroori hai warna garbage value aye gi
    int z = 0;
    while (z < MAX_ZONES) {
        readingCount[z] = 0;
        baselineTemp[z] = 0;
        baselineHumidity[z] = 0;
        baselineSmoke[z] = 0;
        
        int t = 0;
        while (t < MAX_TIME_SERIES) {
            dynamicTemp[z][t] = 0;
            dynamicHumidity[z][t] = 0;
            dynamicSmoke[z][t] = 0;
            t++;
        }
        z++;
    }

    // grids ko bhi zero initialize karna hai takay map saaf rahay
    int r = 0;
    while (r < GRID_ROWS) {
        int c = 0;
        while (c < GRID_COLS) {
            forestGrid[r][c] = 0;
            terrainGrid[r][c] = 0;
            sensorActive[r][c] = true; 
            c++;
        }
        r++;
    }
}

// baseline set kar rahay hain normal forest values ke sath
// Time Complexity: O(z) where z = number of zones 
void EnvAcquisition::initializeBaseline() {
    cout<<"\n  Initializing Static Baseline (A1)"<<endl;
    int z = 0;
    // loop chala kar sab zones ki normal readings set kar do
    while (z < totalZones) {
        baselineTemp[z]     = 25.0 + (z % 3);      // thora bohat temp vary kar diya
        baselineHumidity[z] = 55.0 + (z % 5);      // humidity ko bhi thora change kiya
        baselineSmoke[z]    = 0.0;                  // dhuaan zero hai matlab koi aag nai
        cout<<"  Zone "<<z<<": Temp="<<baselineTemp[z]
            <<"C, Humidity="<<baselineHumidity[z]
            <<"%, Smoke="<<baselineSmoke[z]<<endl;
        z++;
    }
    cout<<"   Baseline ready for "<<totalZones<<" zones"<<endl;
}

// grid setup kar rahay hain jahan har cell ka apna base temperature hoga
// Time Complexity: O(ROWS * COLS) = O(V) where V = total grid cells
void EnvAcquisition::initializeForestGrid() {
    cout<<"\n  Initializing Static Forest Grid (A3)"<<endl;
    int r = 0;
    while (r < GRID_ROWS) {
        int c = 0;
        while (c < GRID_COLS) {
            forestGrid[r][c] = 24.0 + (r + c) * 0.5; 
            terrainGrid[r][c] = forestGrid[r][c];      // orignal grid ka copy dynamic grid mein daal diya
            c++;
        }
        r++;
    }
    display2DForestGrid(); 
    cout<<"   Forest grid ready ("<<GRID_ROWS<<"x"<<GRID_COLS<<")"<<endl;
}

// sensor ki reading catch karne wala function
// Time Complexity: O(1) for direct array access, O(n) if buffer shift needed
void EnvAcquisition::ingestSensorData(int zoneId, double temp, double humidity, double smoke) {
    if (zoneId < 0 || zoneId >= totalZones) {
        cout<<"  [ERROR] Invalid zone ID: "<<zoneId<<endl;
        return;
    }
    if (readingCount[zoneId] >= MAX_TIME_SERIES) {
        cout<<"  [WARNING] Zone "<<zoneId<<" sensor buffer full. Oldest data lost."<<endl;
        int i = 1;
        while (i < MAX_TIME_SERIES) {
            // ek ek kar ke data left side shift ho raha hai
            dynamicTemp[zoneId][i - 1]     = dynamicTemp[zoneId][i];
            dynamicHumidity[zoneId][i - 1] = dynamicHumidity[zoneId][i];
            dynamicSmoke[zoneId][i - 1]    = dynamicSmoke[zoneId][i];
            i++;
        }
        readingCount[zoneId] = MAX_TIME_SERIES - 1; // jagah bana li ek nayi reading ke liye
    }

    int idx = readingCount[zoneId];
    // naya data us specific index pe save kar do
    dynamicTemp[zoneId][idx]     = temp;
    dynamicHumidity[zoneId][idx] = humidity;
    dynamicSmoke[zoneId][idx]    = smoke;
    readingCount[zoneId]++;

    // ab 2D map par bhi update karna hai
    int gridRow = zoneId / GRID_COLS;
    int gridCol = zoneId % GRID_COLS;
    if (gridRow < GRID_ROWS && gridCol < GRID_COLS) {
        terrainGrid[gridRow][gridCol] = temp; // grid mein temp ki entry kardi
    }

    cout<<"  [INGEST] Zone "<<zoneId<<" | Temp="<<temp<<"C | Humidity="<<humidity<<"% | Smoke="<<smoke<<" | Reading #"<<readingCount[zoneId]<<endl;
}

// missing sensor ki value andaza lagane wala function uske 4 neighbours se
// Time Complexity: O(1) - checks at most 4 neighbors (constant)
double EnvAcquisition::interpolateMissing(int row, int col) {
    double sum = 0;
    int count = 0;

    // upar wala check kar rahe hain
    if (row > 0 && sensorActive[row - 1][col]) {
        sum += terrainGrid[row - 1][col];
        count++;
    }
    // neechay wala dekho theek hai ya nahi
    if (row < GRID_ROWS - 1 && sensorActive[row + 1][col]) {
        sum += terrainGrid[row + 1][col];
        count++;
    }
    // left side check
    if (col > 0 && sensorActive[row][col - 1]) {
        sum += terrainGrid[row][col - 1];
        count++;
    }
    // aur akhir main right side
    if (col < GRID_COLS - 1 && sensorActive[row][col + 1]) {
        sum += terrainGrid[row][col + 1];
        count++;
    }

    if (count == 0) {
        // agar koi aas pass ka sensor theek na mile
        cout<<"  [WARNING] No neighbors available for interpolation at ("
            <<row<<","<<col<<")"<<endl;
        return 0.0;
    }

    double estimated = sum / count; // average nikaal li
    terrainGrid[row][col] = estimated;
    cout<<"  [INTERPOLATE] Cell ("<<row<<","<<col
        <<") estimated = "<<estimated<<"C using "<<count<<" neighbors."<<endl;
    return estimated; // estimated value wapas bhej di
}

// sharp changes ya anomalies boundaries detect karta hai
// Time Complexity: O(ROWS * COLS) = O(V) where V = grid cells
void EnvAcquisition::detectBoundaries() {
    printHeader("Boundary Detection on Terrain Grid");
    bool found = false;

    int r = 0;
    // rows wise change check kar rahe hain
    while (r < GRID_ROWS) {
        int c = 0;
        while (c < GRID_COLS - 1) {
            double diff = abs(terrainGrid[r][c] - terrainGrid[r][c + 1]);
            if (diff > ANOMALY_THETA) {
                // difference zayada ho tou anokhi cheez (anomaly) mili
                cout<<"  [BOUNDARY] Sharp change between ("<<r<<","<<c
                    <<")="<<terrainGrid[r][c]<<" and ("<<r<<","<<c + 1
                    <<")="<<terrainGrid[r][c + 1]<<" | Diff="<<diff<<endl;
                found = true;
            }
            c++;
        }
        r++;
    }
    
    r = 0;
    // cols wise farq check ho raha hai
    while (r < GRID_ROWS - 1) {
        int c = 0;
        while (c < GRID_COLS) {
            double diff = abs(terrainGrid[r][c] - terrainGrid[r + 1][c]);
            if (diff > ANOMALY_THETA) {
                // yahan bhi boundary mil gayi
                cout<<"  [BOUNDARY] Sharp change between ("<<r<<","<<c
                    <<")="<<terrainGrid[r][c]<<" and ("<<r + 1<<","<<c
                    <<")="<<terrainGrid[r + 1][c]<<" | Diff="<<diff<<endl;
                found = true;
            }
            c++;
        }
        r++;
    }

    if (!found) {
        // agar kuch ajeeb nahi mila
        cout<<"  No significant boundaries detected."<<endl;
    }
}

// puray data par loop chala kar check karo ke koi khatra tou nahi
// Time Complexity: O(n) where n = number of readings for this zone
void EnvAcquisition::filterAnomalies(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones) return;

    printHeader("Threshold-Based Anomaly Filtering");
    cout<<"  Scanning Zone "<<zoneId<<" ("<<readingCount[zoneId]<<" readings)..."<<endl;

    int i = 0;
    while (i < readingCount[zoneId]) {
        bool anomaly = false;

        if (dynamicTemp[zoneId][i] > TEMP_THRESHOLD) {
            // temp zayada hai aag lagne ka risk hai
            cout<<"  [ANOMALY] Reading #"<<i<<": Temp "<<dynamicTemp[zoneId][i]
                <<"C > "<<TEMP_THRESHOLD<<"C => FIRE RISK"<<endl;
            anomaly = true;
        }
        if (dynamicHumidity[zoneId][i] < HUMIDITY_LOW) {
            // humidity kam hai sookha para hai
            cout<<"  [ANOMALY] Reading #"<<i<<": Humidity "<<dynamicHumidity[zoneId][i]
                <<"% < "<<HUMIDITY_LOW<<"% => DRY CONDITION"<<endl;
            anomaly = true;
        }
        if (dynamicSmoke[zoneId][i] > SMOKE_THRESHOLD) {
            // dhuaan bhi araha hai uff
            cout<<"  [ANOMALY] Reading #"<<i<<": Smoke "<<dynamicSmoke[zoneId][i]
                <<" > "<<SMOKE_THRESHOLD<<" => POSSIBLE FIRE"<<endl;
            anomaly = true;
        }
        if (!anomaly) {
            // sab set hai normal chal raha hai
            cout<<"  Reading #"<<i<<": Normal"<<endl;
        }
        i++;
    }
}

// purani safe value se current wali ko compare karna hai
// Time Complexity: O(1) - direct array access and comparison
void EnvAcquisition::compareWithBaseline(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones || readingCount[zoneId] == 0) {
        cout<<"  [INFO] No readings to compare for Zone "<<zoneId<<endl;
        return;
    }

    printHeader("Comparing with Static Baseline (A1)");
    int latest = readingCount[zoneId] - 1;
    
    // farq (deviation) calculate kar rahay
    double tempDev  = abs(dynamicTemp[zoneId][latest] - baselineTemp[zoneId]);
    double humDev   = abs(dynamicHumidity[zoneId][latest] - baselineHumidity[zoneId]);
    double smokeDev = abs(dynamicSmoke[zoneId][latest] - baselineSmoke[zoneId]);

    cout<<"  Zone "<<zoneId<<" Latest vs Baseline:"<<endl;
    cout<<"    Temperature: "<<dynamicTemp[zoneId][latest]<<"C vs "
        <<baselineTemp[zoneId]<<"C (deviation: "<<tempDev<<")"<<endl;
    cout<<"    Humidity:    "<<dynamicHumidity[zoneId][latest]<<"% vs "
        <<baselineHumidity[zoneId]<<"% (deviation: "<<humDev<<")"<<endl;
    cout<<"    Smoke:       "<<dynamicSmoke[zoneId][latest]<<" vs "
        <<baselineSmoke[zoneId]<<" (deviation: "<<smokeDev<<")"<<endl;

    if (tempDev > ANOMALY_THETA || smokeDev > ANOMALY_THETA) {
        // threshold cross kiya tou alert kardo
        cout<<"  >> STATUS: ANOMALY DETECTED!"<<endl;
    } else {
        // na kiya tou theek hai
        cout<<"  >> STATUS: Within normal range."<<endl;
    }
}

// 1D time series print karta hai zone ke liye
// Time Complexity: O(n) where n = number of readings to display
void EnvAcquisition::display1DTimeSeries(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones) return;

    printHeader("1D Time Series Data");
    cout<<"  Zone "<<zoneId<<" | Readings: "<<readingCount[zoneId]<<endl;
    cout<<"  Time  | Temp(C) | Humidity(%) | Smoke"<<endl;
    cout<<"  ------|---------|-------------|------"<<endl;

    int i = 0;
    while (i < readingCount[zoneId]) {
        // har entry show kar rahay hain tabular form mein
        cout<<"  t="<<i<<"   | "<<dynamicTemp[zoneId][i]
            <<"    | "<<dynamicHumidity[zoneId][i]
            <<"          | "<<dynamicSmoke[zoneId][i]<<endl;
        i++;
    }
    if (readingCount[zoneId] == 0) {
        cout<<"  (no readings recorded yet)"<<endl;
    }
}

// 2D grid dikhane wala function
// Time Complexity: O(ROWS * COLS) = O(V) where V = total grid cells
void EnvAcquisition::display2DForestGrid() {
    cout<<"\n  2D Forest Zone Grid (Current Temperatures)"<<endl;
    cout<<"        ";
    
    int c = 0;
    while (c < GRID_COLS) {
        cout<<"Col"<<c<<"   ";
        c++;
    }
    cout<<endl;

    int r = 0;
    while (r < GRID_ROWS) {
        cout<<"  Row"<<r<<" ";
        int c2 = 0;
        while (c2 < GRID_COLS) {
            if (!sensorActive[r][c2]) {
                // agar sensor off ho to x bana do
                cout<<"  X.XX  ";
            } else {
                // active hai to reading print karo
                cout<<"  "<<terrainGrid[r][c2]<<"  ";
            }
            c2++;
        }
        cout<<endl;
        r++;
    }
}

// single zone ki base aur current reading summary
// Time Complexity: O(1) - displays single zone data
void EnvAcquisition::displayZoneConditions(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones) return;

    printHeader("Zone Condition Summary");
    cout<<"  Zone ID: "<<zoneId<<endl;
    cout<<"  Baseline => Temp: "<<baselineTemp[zoneId]
        <<"C | Humidity: "<<baselineHumidity[zoneId]
        <<"% | Smoke: "<<baselineSmoke[zoneId]<<endl;

    if (readingCount[zoneId] > 0) {
        int latest = readingCount[zoneId] - 1;
        // latest available read show karo
        cout<<"  Current  => Temp: "<<dynamicTemp[zoneId][latest]
            <<"C | Humidity: "<<dynamicHumidity[zoneId][latest]
            <<"% | Smoke: "<<dynamicSmoke[zoneId][latest]<<endl;
    } else {
        // reading hi nahi aye
        cout<<"  Current  => No live readings yet."<<endl;
    }
}

// saray zones ki overview summary dikhanay ke liye
// Time Complexity: O(z) where z = number of zones (constant MAX_ZONES)
void EnvAcquisition::displayAllZonesSummary() {
    printHeader("All Zones Summary");
    cout<<"  Zone | Baseline Temp | Current Temp | Readings"<<endl;
    cout<<"  -----|---------------|--------------|--------"<<endl;
    
    int z = 0;
    while (z < totalZones) {
        cout<<"   "<<z<<"   |    "<<baselineTemp[z]<<"C      |    ";
        if (readingCount[z] > 0) {
            // reading milli tou dikhai
            cout<<dynamicTemp[z][readingCount[z] - 1]<<"C";
        } else {
            // warna na kardia
            cout<<"N/A    ";
        }
        cout<<"      |  "<<readingCount[z]<<endl;
        z++;
    }
}

// noise filter karta hai aur bad/invalid data discard karta hai
// Time Complexity: O(n) where n = number of readings to validate
void EnvAcquisition::validateAndFilterNoise(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones || readingCount[zoneId] < 2) {
        cout<<"  [INFO] Not enough readings for noise filtering."<<endl;
        return;
    }

    printHeader("Noise Validation and Filtering");
    cout<<"  Scanning Zone "<<zoneId<<"..."<<endl;

    int i = 1;
    // pichli reading se difference nikalna start
    while (i < readingCount[zoneId]) {
        double diff = abs(dynamicTemp[zoneId][i] - dynamicTemp[zoneId][i - 1]);
        if (diff >= NOISE_DELTA) {
            // bara jump aya hai, zaroor noise hogi
            cout<<"  [NOISE] Reading #"<<i<<": Temp jumped from "
                <<dynamicTemp[zoneId][i - 1]<<" to "<<dynamicTemp[zoneId][i]
                <<" (diff="<<diff<<" >= delta="<<NOISE_DELTA<<")"<<endl;
            // purani reading replace ki
            dynamicTemp[zoneId][i] = dynamicTemp[zoneId][i - 1];
            cout<<"         => Corrected to "<<dynamicTemp[zoneId][i]<<endl;
        }
        
        // check physically allowed values
        if (dynamicTemp[zoneId][i] < -50 || dynamicTemp[zoneId][i] > 100) {
            // sensor ne pagal wali reading di
            cout<<"  [INVALID] Reading #"<<i<<": Value "<<dynamicTemp[zoneId][i]
                <<" is outside physical limits. Replacing with previous."<<endl;
            dynamicTemp[zoneId][i] = dynamicTemp[zoneId][i - 1];
        }
        i++;
    }
    cout<<"  >> Noise filtering complete."<<endl;
}

// getters sab start yahan se

// Time Complexity: O(1) - direct array access
double EnvAcquisition::getCurrentTemp(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones || readingCount[zoneId] == 0) {
        return 0;
    }
    // simple last index ka element bhej diya
    return dynamicTemp[zoneId][readingCount[zoneId] - 1];
}

// Time Complexity: O(1) - direct array access
double EnvAcquisition::getCurrentHumidity(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones || readingCount[zoneId] == 0) {
        return 0;
    }
    return dynamicHumidity[zoneId][readingCount[zoneId] - 1];
}

// Time Complexity: O(1) - direct array access
double EnvAcquisition::getCurrentSmoke(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones || readingCount[zoneId] == 0) {
        return 0;
    }
    return dynamicSmoke[zoneId][readingCount[zoneId] - 1];
}

// Time Complexity: O(1) - direct array access
int EnvAcquisition::getReadingCount(int zoneId) {
    if (zoneId < 0 || zoneId >= totalZones) {
        return 0; // count zero agar id ghalat di
    }
    return readingCount[zoneId];
}

// Time Complexity: O(1) - direct array access
double EnvAcquisition::getGridValue(int row, int col) {
    if (row < 0 || row >= GRID_ROWS || col < 0 || col >= GRID_COLS) {
        return 0;
    }
    return terrainGrid[row][col];
}

// sensor off / fail mark karne ke liye 
// Time Complexity: O(1) - direct array access
void EnvAcquisition::setSensorFailed(int row, int col) {
    if (row >= 0 && row < GRID_ROWS && col >= 0 && col < GRID_COLS) {
        // array index valid hone pe sensor bnd kiya
        sensorActive[row][col] = false;
        cout<<"  [SENSOR FAIL] Sensor at ("<<row<<","<<col<<") marked as failed."<<endl;
    }
}
