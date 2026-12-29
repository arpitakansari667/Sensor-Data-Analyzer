
// Sensor Data Analyzer (simple version)
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>   // sort, min, max
#include <cmath>       // fabs
using namespace std;

const int K = 5;       // window size

// Middle value of a list
double median(vector<double> v) {
    sort(v.begin(), v.end());
    int n = v.size();
    if (n % 2 == 1) return v[n / 2];
    return (v[n / 2 - 1] + v[n / 2]) / 2;
}

// Analyzes one sensor and returns the number of spikes found
int analyze(string name, vector<string> time, vector<double> data,
            double low, double high, double maxJump, ofstream& out) {
    vector<double> clean;      // data with faulty values replaced
    int spikes = 0;
    int n = data.size();

    cout << "\n" << name << " spikes:\n";

    for (int i = 0; i < n; i++) {
        // 1. Usual value = median of the previous K readings
        double usual = data[i];            // first reading has no history
        if (i > 0) {
            vector<double> previous;
            for (int j = max(0, i - K); j < i; j++)
                previous.push_back(data[j]);
            usual = median(previous);
        }

        // 2. Check for a fault
        string status = "OK";
        if (data[i] < low || data[i] > high)
            status = "OUT_OF_RANGE";
        else if (fabs(data[i] - usual) > maxJump)
            status = "SUDDEN_JUMP";

        // 3. Replace a faulty value
        if (status == "OK") {
            clean.push_back(data[i]);
        } else {
            clean.push_back(usual);
            spikes++;
            cout << "  " << time[i] << "  " << data[i] << "  " << status << "\n";
        }

        // 4. Look at the last K readings: average, min and max
        double sum = 0;
        double smallest = data[i];
        double largest = data[i];
        int count = 0;
        for (int j = max(0, i - K + 1); j <= i; j++) {
            sum += clean[j];
            smallest = min(smallest, data[j]);
            largest = max(largest, data[j]);
            count++;
        }

        // 5. Save one line of results
        out << name << "," << time[i] << "," << data[i] << "," << sum / count
            << "," << smallest << "," << largest << "," << status << "\n";
    }
    return spikes;
}

int main() {
    ifstream in("sensor_readings.csv");
    if (!in) {
        cout << "Cannot open sensor_readings.csv\n";
        return 1;
    }

    vector<string> time;
    vector<double> temperature, pressure;
    string line;
    getline(in, line);                     // skip the heading

    while (getline(in, line)) {
        stringstream row(line);
        string t;
        double temp, pres;
        char comma;
        getline(row, t, ',');              // text up to the first comma
        if (row >> temp >> comma >> pres) {   // skip rows without two numbers
            time.push_back(t);
            temperature.push_back(temp);
            pressure.push_back(pres);
        }
    }

    ofstream out("analyzed_output.csv");
    if (!out) {
        cout << "Cannot write analyzed_output.csv. Close it if it is open.\n";
        return 1;
    }
    out << "Sensor,Timestamp,Raw,Smoothed,Min,Max,Status\n";

    cout << "Readings processed: " << time.size() << "\n";
    int total = analyze("Temperature", time, temperature, 15, 40, 3, out);
    total += analyze("Pressure", time, pressure, 95, 108, 2, out);
    cout << "\nTotal spikes: " << total << "\n";
    return 0;
}