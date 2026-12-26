// queue_server.cpp
// backend server for python gui
// python talks to this file using pipes
#include <iostream>
#include <string>
using namespace std;

const int MAX = 5; // max queue size
    
class CircularQueue {
private:
    int arr[MAX]; // array for queue
    int front;    // first index
    int rear;     // last index
    int count;    // total items

public:
    CircularQueue() { // default setup
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty() { return count == 0; }
    bool isFull() { return count == MAX; }
    int size() { return count; }

    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue is full. Cannot enqueue "
                 << value << endl;
            return;
        }
        // move rear with wrap around
        rear = (rear + 1) % MAX;
        arr[rear] = value;
        count++;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty. Nothing to dequeue."
                 << endl;
            return -1;
        }
        int removed = arr[front];
        front = (front + 1) % MAX;
        count--;
        return removed;
    }

    int firstElement() {
        if (isEmpty()) {
            cout << "Queue is empty. No first element."
                 << endl;
            return -1;
        }
        return arr[front];
    }

    void clear() {
        front = 0;
        rear = -1;
        count = 0;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Queue (front to rear): ";
        for (int i = 0; i < count; i++) {
            cout << arr[(front + i) % MAX] << " ";
        }
        cout << "[front = " << front
             << ", rear = " << rear << "]" << endl;
    }

    // python getters
    int getFront() { return front; }
    int getRear() { return rear; }
    int getSlot(int k) { return arr[k]; }
};

// format string for python
void sendReply(CircularQueue& q, const string& message) {
    cout << message << "|" << q.getFront() << "|"
         << q.getRear() << "|" << q.size() << "|";
    for (int k = 0; k < MAX; k++) {
        if (k > 0) cout << " ";
        // check if index is valid
        bool inQueue =
            ((k - q.getFront() + MAX) % MAX) < q.size();
        if (inQueue) {
            cout << q.getSlot(k);
        } else {
            // dash for empty slot
            cout << "-";
        }
    }
    // flush directly to python
    cout << endl;
}

int main() {
    CircularQueue q;
    string command;

    // read commands loop
    while (cin >> command) {
        if (command == "Q") {
            break; // quit
        } else if (command == "E") {
            int value;
            // read number
            if (!(cin >> value)) break;
            if (q.isFull()) {
                // check full first
                sendReply(q, "Queue is full");
            } else {
                q.enqueue(value);
                sendReply(q, "Enqueued " + to_string(value));
            }
        } else if (command == "D") {
            if (q.isEmpty()) {
                sendReply(q, "Queue is empty");
            } else {
                int value = q.dequeue();
                sendReply(q, "Dequeued " + to_string(value));
            }
        } else if (command == "S") {
            // send state command
            sendReply(q, "State");
        } else {
            sendReply(q, "Unknown command");
        }
    }
    return 0;
}