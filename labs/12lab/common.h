// common.h : record type, file reading and timing (shared by every role)
#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
using namespace std;

struct Record {
    int key;
    string info;
};

const int MAX_RECORDS = 10000;
const int SEARCHES = 1000;
const int REPEAT = 100;

// read the CSV file; returns how many records were read
int loadDataset(string fileName, Record recs[]) {
    ifstream in(fileName);
    if (!in) {
        cout << "Cannot open " << fileName << endl;
        return 0;
    }
    string line;
    getline(in, line);
    int count = 0;
    while (count < MAX_RECORDS && getline(in, line)) {
        int comma = line.find(',');
        recs[count].key = stoi(line.substr(0, comma));
        recs[count].info = line.substr(comma + 1);
        count++;
    }
    return count;
}

// read the keys that are NOT in the dataset (one per line)
int loadKeys(string fileName, int keys[]) {
    ifstream in(fileName);
    int count = 0;
    while (count < SEARCHES && in >> keys[count])
        count++;
    return count;
}

double millisSince(chrono::steady_clock::time_point start) {
    auto end = chrono::steady_clock::now();
    return chrono::duration<double, milli>(end - start).count();
}

