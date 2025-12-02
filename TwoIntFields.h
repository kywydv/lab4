#pragma once
#include <iostream>
#include <mutex>
#include <string>
#include <sstream>
#include <stdexcept>

using namespace std;

class TwoIntFields {
private:
    int field0;
    int field1;
    mutable mutex m0;
    mutable mutex m1;

public:
    TwoIntFields(int v0 = 0, int v1 = 0) : field0(v0), field1(v1) {}

    int get(size_t index) const {
        if (index == 0) {
            lock_guard<mutex> lock(m0);
            return field0;
        }
        else if (index == 1) {
            lock_guard<mutex> lock(m1);
            return field1;
        }
        else {
            throw out_of_range("invalid index");
        }
    }

    void set(size_t index, int value) {
        if (index == 0) {
            lock_guard<mutex> lock(m0);
            field0 = value;
        }
        else if (index == 1) {
            lock_guard<std::mutex> lock(m1);
            field1 = value;
        }
        else {
            throw out_of_range("invalid index");
        }
    }

    operator string() const {
        scoped_lock lock(m0, m1);
        ostringstream oss;
        oss << "{" << field0 << ", " << field1 << "}";
        return oss.str();
    }
};

