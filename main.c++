#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Workload.h"

using namespace std;

int main() {
    const size_t OPS_PER_FILE = 200000;

    Probabilities probA{ 0.25, 0.05, 0.05, 0.25, 0.40 };

    Probabilities probB{ 0.20, 0.20, 0.20, 0.20, 0.20 };

    Probabilities probC{ 0.05, 0.05, 0.70, 0.05, 0.15 };

    const char* scenarioNames[] = { "A", "B", "C" };
    Probabilities scenarios[] = { probA, probB, probC };

    for (int s = 0; s < 3; ++s) {
        for (int threadsCount = 1; threadsCount <= 3; ++threadsCount) {
            for (int t = 0; t < threadsCount; ++t) {
                ostringstream fname;
                fname << "actions_" << scenarioNames[s]
                    << "_" << threadsCount
                    << "_" << t << ".txt";
                generateFile(fname.str(), OPS_PER_FILE, scenarios[s]);
            }
        }
    }
        
    for (int s = 0; s < 3; ++s) {
        cout << "Scenario " << scenarioNames[s] << ":\n";
        for (int threadsCount = 1; threadsCount <= 3; ++threadsCount) {
            vector<string> filenames;
            for (int t = 0; t < threadsCount; ++t) {
                ostringstream fname;
                fname << "actions_" << scenarioNames[s]
                    << "_" << threadsCount
                    << "_" << t << ".txt";
                filenames.push_back(fname.str());
            }

            double ms = measureScenario(filenames);
            cout << "  threads = " << threadsCount
                << " -> " << ms << " ms\n";
        }
        cout << "---------------------------\n";
    }

    return 0;
}

