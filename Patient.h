
#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    string patientID;
    string name;
    int priority;
    int order;
    string status;

    Patient(string id, string n, int p, int o) {
        patientID = id;
        name = n;
        priority = p;
        order = o;
        status = "Waiting";
    }
};

#endif
