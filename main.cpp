#include <iostream>
#include <string>
#include <iomanip>
#include <map>
#include <cmath>
#include <vector>

using namespace std;

struct Component {
    double value = -1.0;
    string unit = "";
    bool provided = false;
};


double normalize(double val, string unit) {
    if (unit == "mV" || unit == "mA" || unit == "mW") return val * 0.001;
    if (unit == "kV" || unit == "kOhm" || unit == "kW") return val * 1000.0;
    if (unit == "MA" || unit == "MOhm" || unit == "MW") return val * 1000000.0;
    return val; // Default base unit
}

void parseInput(string input, Component &v, Component &i, Component &r, Component &p) {
    size_t split = input.find_first_not_of("0123456789.");
    if (split == string::npos) return;

    double val = stod(input.substr(0, split));
    string unit = input.substr(split);

    if (unit == "V" || unit == "mV" || unit == "kV") {
        v.value = normalize(val, unit); v.provided = true;
    } else if (unit == "A" || unit == "mA") {
        i.value = normalize(val, unit); i.provided = true;
    } else if (unit == "Ohm" || unit == "kOhm" || unit == "MOhm") {
        r.value = normalize(val, unit); r.provided = true;
    } else if (unit == "W" || unit == "mW" || unit == "kW") {
        p.value = normalize(val, unit); p.provided = true;
    }
}

int main() {
    Component V, I, R, P;
    string input;
    int count = 0;

    cout << "--- Unit-Aware Circuit Calculator ---" << endl;
    cout << "Enter at least 2 values (e.g., 10V, 2mA, 5kOhm, 100mW). Type 'done' to calculate:" << endl;

    while (cin >> input && input != "done") {
        parseInput(input, V, I, R, P);
    }

    // Check count of provided variables
    if (V.provided) count++;
    if (I.provided) count++;
    if (R.provided) count++;
    if (P.provided) count++;

    if (count < 2) {
        cout << "Error: Insufficient data. Need at least 2 parameters." << endl;
        return 1;
    }


    if (V.provided && I.provided) {
        if (!R.provided) R.value = V.value / I.value;
        if (!P.provided) P.value = V.value * I.value;
    } else if (V.provided && R.provided) {
        if (!I.provided) I.value = V.value / R.value;
        if (!P.provided) P.value = (V.value * V.value) / R.value;
    } else if (I.provided && R.provided) {
        if (!V.provided) V.value = I.value * R.value;
        if (!P.provided) P.value = (I.value * I.value) * R.value;
    } else if (P.provided && V.provided) {
        if (!I.provided) I.value = P.value / V.value;
        if (!R.provided) R.value = (V.value * V.value) / P.value;
    }

    //  Check (The 'Reject Inconsistent Entries' requirement)
    if (count >= 3) {
        double tolerance = 0.01; // 1% tolerance for floating point
        if (abs(V.value - (I.value * R.value)) > (V.value * tolerance)) {
            cout << "REJECTED: Inconsistent entries detected! V != I * R" << endl;
            return 1;
        }
    }


    cout << fixed << setprecision(4);
    cout << "\n--- Results (Base Units) ---" << endl;
    cout << "Voltage:    " << V.value << " V" << endl;
    cout << "Current:    " << I.value << " A" << endl;
    cout << "Resistance: " << R.value << " Ohm" << endl;
    cout << "Power:      " << P.value << " W" << endl;

    return 0;
}
