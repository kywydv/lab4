#pragma once
#include "TwoIntFields.h"

#include <vector>
#include <string>
#include <fstream>
#include <random>
#include <chrono>
#include <thread>
#include <stdexcept>

using namespace std;

enum class CommandType { Read, Write, ToString };

struct Command {
    CommandType type;
    int fieldIndex;  
    int value;       
};

struct Probabilities {
    double pRead0;
    double pWrite0;
    double pRead1;
    double pWrite1;
    double pString;
};


inline vector<Command> loadCommands(const string& filename) {
    ifstream in(filename);
    if (!in) {
        throw runtime_error("Cannot open file: " + filename);
    }

    vector<Command> cmds;
    string op;
    while (in >> op) {
        if (op == "read") {
            int idx;
            in >> idx;
            cmds.push_back({ CommandType::Read, idx, 0 });
        }
        else if (op == "write") {
            int idx, val;
            in >> idx >> val;
            cmds.push_back({ CommandType::Write, idx, val });
        }
        else if (op == "string") {
            cmds.push_back({ CommandType::ToString, -1, 0 });
        }
        else {
            throw runtime_error("Unknown operation: " + op);
        }
    }
    return cmds;
}


inline void generateFile(const string& filename,
    size_t operationsCount,
    const Probabilities& p) {
    ofstream out(filename);
    if (!out) {
        throw runtime_error("Cannot open file for writing: " + filename);
    }

    random_device rd;
    mt19937 gen(rd());
    discrete_distribution<int> dist({ p.pRead0,p.pWrite0,p.pRead1,p.pWrite1,p.pString});

    for (size_t i = 0; i < operationsCount; ++i) {
        int choice = dist(gen);
        switch (choice) {
        case 0: out << "read 0\n"; break;
        case 1: out << "write 0 1\n"; break;  
        case 2: out << "read 1\n"; break;
        case 3: out << "write 1 1\n"; break;
        case 4: out << "string\n"; break;
        }
    }
}


inline void executeCommands(const vector<Command>& cmds, TwoIntFields& data) {
    for (const auto& c : cmds) {
        switch (c.type) {
        case CommandType::Read:
            (void)data.get(static_cast<size_t>(c.fieldIndex));
            break;
        case CommandType::Write:
            data.set(static_cast<size_t>(c.fieldIndex), c.value);
            break;
        case CommandType::ToString: {
            string s = static_cast<string>(data);
            (void)s;
            break;
        }
        }
    }
}


inline double measureScenario(const vector<string>& filenames) {
    vector<vector<Command>> allCmds;
    allCmds.reserve(filenames.size());
    for (const auto& name : filenames) {
        allCmds.push_back(loadCommands(name));
    }

    TwoIntFields data(0, 0);

    auto start = chrono::steady_clock::now();

    vector<thread> threads;
    for (size_t i = 0; i < filenames.size(); ++i) {
        threads.emplace_back(
            [&data](const vector<Command>& cmds) {
                executeCommands(cmds, data);
            },
            cref(allCmds[i])
        );
    }

    for (auto& t : threads) {
        t.join();
    }

    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> diff = end - start;
    return diff.count(); 
}
