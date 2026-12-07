
#ifndef PATIENT_LIST_H
#define PATIENT_LIST_H

#include <iostream>
#include "Patient.h"
using namespace std;

// Create a linked list node
struct Node {
    Patient data;
    Node* next;

    Node(Patient p) : data(p) {
    next = NULL;
    }
};

class PatientList {
private:
    Node* head;
    int count;

public:
    // Constructor
    PatientList() {
        head = NULL;
        count = 1;
    }

    // Register a new patient
    Patient* registerPatient(string id, string name, int priority) {

        // Check empty input
        if (id.empty() || name.empty()) {
           cout << "Patient ID and name cannot be empty!\n";
           return NULL;
        }

        // Check duplicate patient ID
        Node* current = head;

        while (current != NULL) {
            if (current->data.patientID == id) {
                cout << "Patient ID already exists!\n";
                return NULL;
            }

            current = current->next;
        }

        // Check priority level
        if (priority < 1 || priority > 3) {
            cout << "Invalid priority level!\n";
            return NULL;
        }

        // Create new patient
        Patient p(id, name, priority, count);

        Node* newNode = new Node(p);

        // Insert patient into linked list
        if (head == NULL) {
            head = newNode;
        }
        else {
            current = head;

            while (current->next != NULL) {
                current = current->next;
            }

            current->next = newNode;
        }

        count++;

        cout << "Patient registered successfully!\n";

        return &(newNode->data);
    }

    // Display all patient records
    void displayRecords() {

        if (head == NULL) {
            cout << "No patient records found.\n";
            return;
        }

        Node* current = head;

        cout << "\n===== PATIENT RECORDS =====\n";

        while (current != NULL) {

            cout << "Patient ID: "
                 << current->data.patientID << endl;

            cout << "Name: "
                 << current->data.name << endl;

            cout << "Priority: "
                 << current->data.priority << endl;

            cout << "Registration Order: "
                 << current->data.order << endl;

            cout << "Status: "
                 << current->data.status << endl;

            cout << "----------------------\n";

            current = current->next;
        }
    }

    // Update patient treatment status
    void updateStatus(string id, string newStatus) {

        Node* current = head;

        while (current != NULL) {

            if (current->data.patientID == id) {
                current->data.status = newStatus;

                cout << "Patient status updated!\n";
                return;
            }

            current = current->next;
        }

        cout << "Patient not found!\n";
    }

    // Allow other modules to access patient records
    Node* getHead() {
        return head;
    }

    // Destructor
    ~PatientList() {

        Node* current = head;

        while (current != NULL) {
            Node* temp = current;
            current = current->next;

            delete temp;
        }
    }
};

#endif
