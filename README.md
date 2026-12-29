# Sensor Data Analyzer (C++)

## Overview
A C++ program that reads timestamped temperature and pressure readings from a CSV file, detects anomalies, smooths the signals and exports the results to CSV. Tested on simulated sensor data.

## Key Features
* **CSV File Handling:** Reads `sensor_readings.csv` and writes `analyzed_output.csv`.
* **Rolling Median Spike Detector:** Uses the median of up to 5 previous readings as the baseline.
* **Two Anomaly Checks:**
  * `OUT_OF_RANGE`: Outside the safe limits (temperature 15–40 °C, pressure 95–108 kPa).
  * `SUDDEN_JUMP`: Differs from the recent median by more than 3 °C or 2 kPa.
* **Smoothing:** Replaces flagged readings with the median, then applies a 5-point moving average.
* **Sliding Window Min/Max:** Tracks the lowest and highest raw values among the last 5 readings.

## Results
* **Input:** 50 rows, each with a temperature and a pressure reading
* **Anomalies detected:** 7 (5 temperature, 2 pressure)
* **Output:** 100 result rows (50 temperature, followed by 50 pressure)

![Terminal Output](terminal_output.png)

## Output Columns
`Sensor, Timestamp, Raw, Smoothed, Min, Max, Status`

## How to Compile and Run
    g++ -std=c++17 main.cpp -o analyzer
    ./analyzer        # Linux / macOS
    .\analyzer.exe    # Windows

## Tools and Concepts
C++ STL (`vector`, `string`, `algorithm`, `cmath`), file handling (`fstream`, `sstream`), sliding window, rolling median and moving average.
