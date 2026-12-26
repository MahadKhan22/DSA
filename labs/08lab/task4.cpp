#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int id;        // token num
    string name;   // patient name
    Patient* next; // next patient
};

class WaitingRoom {
private:
    Patient* front; // front of line
    Patient* rear;  // end of line
    int nextId;     // id for next person

    // delete all patient nodes
    void freeAll() {
        while (front != nullptr) {
            Patient* temp = front; // temp node to delete
            front = front->next;
            delete temp;
        }
        rear = nullptr; // reset rear pointer
    }

public:
    WaitingRoom() { // default setup
        front = nullptr;
        rear = nullptr;
        nextId = 1;
    }

    // destructor calls freeAll
    ~WaitingRoom() { freeAll(); }

    // add patient to queue
    void RegisterPatient(string name) {
        Patient* p = new Patient;
        p->id = nextId++; // assign id and increase
        p->name = name;
        p->next = nullptr; // no next patient

        if (front == nullptr) {
            front = p; // first person in empty line
            rear = p;
        } else {
            rear->next = p; // add to end of line
            rear = p;
        }
        cout << name << " registered with ID " << p->id
             << endl;
    }

    // remove first patient
    void ServePatient() {
        if (front == nullptr) {
            cout << "No patient is waiting." << endl;
            return;
        }
        Patient* temp = front; // patient to serve
        cout << "Serving ID " << temp->id << ": "
             << temp->name << endl;
        front = front->next; // move front forward
        if (front == nullptr) {
            rear = nullptr; // list is now empty
        }
        delete temp; // delete patient node
    }

    void CancelAll() {
        freeAll();
        // do not reset id counter
        cout << "All appointments cancelled. "
             << "Doctor can go to lunch." << endl;
    }

    // check if line is empty
    bool CanDoctorGoHome() { return front == nullptr; }

    void ShowAllPatients() {
        if (front == nullptr) {
            cout << "No patient is waiting." << endl;
            return;
        }
        cout << "Waiting:";
        Patient* temp = front; // start at front
        while (temp != nullptr) {
            cout << " [" << temp->id << " "
                 << temp->name << "]";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    WaitingRoom room; // init waiting room
    cout << boolalpha; // print booleans as words

    room.RegisterPatient("Ali");   // id 1
    room.RegisterPatient("Sara");  // id 2
    room.RegisterPatient("Ahmed"); // id 3
    room.ShowAllPatients();        // three patients waiting

    room.ServePatient();           // serve first person
    room.ShowAllPatients();        // two left

    cout << "Can doctor go home? "
         << room.CanDoctorGoHome() << endl;
    room.CancelAll();              // clear line for lunch
    cout << "Can doctor go home? "
         << room.CanDoctorGoHome() << endl;

    room.ServePatient();           // fails because empty
    room.RegisterPatient("Usman"); // id keeps going up
    room.ShowAllPatients();

    room.CancelAll();              // cleanup memory
    return 0;
}