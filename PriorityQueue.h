#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <iostream>
#include "Patient.h"
#include "PatientList.h"
using namespace std;

// Priority Queue for the treatment queue (Binary Min-Heap)
//
// - Priority 1 is the most urgent, 3 is the least urgent.
// - If two patients have the same priority, the one who
//   registered first (smaller order) is treated first.
// - The heap stores pointers to patients that live in
//   PatientList, so a status change here also shows up
//   in PatientList::displayRecords().
class PriorityQueue {
private:
    Patient** heap;   // dynamic array of Patient pointers
    int capacity;
    int size;

    // Returns true if patient a should be treated before patient b
    bool comesBefore(Patient* a, Patient* b) {
        if (a->priority != b->priority) {
            return a->priority < b->priority;
        }
        return a->order < b->order;
    }

    void swap(int i, int j) {
        Patient* temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    // Double the array size when it is full
    void resize() {
        capacity = capacity * 2;
        Patient** newHeap = new Patient*[capacity];

        for (int i = 0; i < size; i++) {
            newHeap[i] = heap[i];
        }

        delete[] heap;
        heap = newHeap;
    }

    // Move a node up until the heap order is correct
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (comesBefore(heap[index], heap[parent])) {
                swap(index, parent);
                index = parent;
            }
            else {
                break;
            }
        }
    }

    // Move a node down until the heap order is correct
    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int first = index;

            if (left < size && comesBefore(heap[left], heap[first])) {
                first = left;
            }

            if (right < size && comesBefore(heap[right], heap[first])) {
                first = right;
            }

            if (first == index) {
                break;
            }

            swap(index, first);
            index = first;
        }
    }

    // Check if a patient ID is already in the queue
    bool contains(string id) {
        for (int i = 0; i < size; i++) {
            if (heap[i]->patientID == id) {
                return true;
            }
        }
        return false;
    }

    // Copying is not allowed (the heap owns its array)
    PriorityQueue(const PriorityQueue&);
    PriorityQueue& operator=(const PriorityQueue&);

public:
    // Constructor
    PriorityQueue() {
        capacity = 10;
        size = 0;
        heap = new Patient*[capacity];
    }

    // Add a patient to the treatment queue
    void enqueue(Patient* p) {

        if (p == NULL) {
            cout << "Invalid patient!\n";
            return;
        }

        if (contains(p->patientID)) {
            cout << "Patient is already in the queue!\n";
            return;
        }

        if (size == capacity) {
            resize();
        }

        p->status = "Waiting";
        heap[size] = p;
        heapifyUp(size);
        size++;

        cout << "Patient " << p->patientID
             << " added to the treatment queue.\n";
    }

    // Remove and return the most urgent patient
    Patient* dequeue() {

        if (isEmpty()) {
            cout << "No patients in the queue.\n";
            return NULL;
        }

        Patient* next = heap[0];

        heap[0] = heap[size - 1];
        size--;

        if (size > 0) {
            heapifyDown(0);
        }

        return next;
    }

    // Call the next patient for treatment
    Patient* serveNextPatient() {

        Patient* p = dequeue();

        if (p != NULL) {
            p->status = "In Treatment";

            cout << "Now serving: " << p->name
                 << " (ID: " << p->patientID
                 << ", Priority: " << p->priority << ")\n";
        }

        return p;
    }

    // Look at the most urgent patient without removing them
    Patient* peek() {
        if (isEmpty()) {
            return NULL;
        }
        return heap[0];
    }

    bool isEmpty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }

    // Add every "Waiting" patient from the patient list to the queue
    void loadFromList(PatientList& list) {

        Node* current = list.getHead();

        while (current != NULL) {
            if (current->data.status == "Waiting" &&
                !contains(current->data.patientID)) {
                enqueue(&(current->data));
            }
            current = current->next;
        }
    }

    // Display the queue in treatment order (does not change the queue)
    void displayQueue() {

        if (isEmpty()) {
            cout << "No patients in the queue.\n";
            return;
        }

        // Copy the heap, then remove from the copy one by one
        PriorityQueue temp;
        for (int i = 0; i < size; i++) {
            if (temp.size == temp.capacity) {
                temp.resize();
            }
            temp.heap[temp.size] = heap[i];
            temp.size++;
        }

        cout << "\n===== TREATMENT QUEUE =====\n";

        int position = 1;
        while (!temp.isEmpty()) {
            Patient* p = temp.dequeue();

            cout << position << ". "
                 << p->name
                 << " | ID: " << p->patientID
                 << " | Priority: " << p->priority
                 << " | Order: " << p->order << endl;

            position++;
        }

        cout << "---------------------------\n";
    }

    // Destructor (patients belong to PatientList, so only the array is deleted)
    ~PriorityQueue() {
        delete[] heap;
    }
};

#endif
