#include <iostream>
using namespace std;

class Node {
public:
    int data;   // the data
    Node* next; // next node link
};

class LinkedQueue {
private:
    Node* front; // first node
    Node* rear;  // last node
    int count;   // total items

public:
    LinkedQueue() { // empty queue setup
        front = nullptr;
        rear = nullptr;
        count = 0;
    }

    // call clear to free memory
    ~LinkedQueue() { clear(); }

    // check if front pointer is null
    bool isEmpty() { return front == nullptr; }

    // return item count
    int size() { return count; }

    void enqueue(int value) {
        Node* newNode = new Node; // make a new node
        newNode->data = value;
        // last node so nothing next
        newNode->next = nullptr;

        if (isEmpty()) {
            // first node in list
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode; // link after old last
            rear = newNode;       // set as new rear
        }
        count++;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty. Nothing to dequeue."
                 << endl;
            return -1;
        }
        // save front node to delete later
        Node* temp = front;
        int value = temp->data; // save value
        front = front->next;    // move front forward
        if (front == nullptr) {
            // reset rear if list is empty now
            rear = nullptr;
        }
        delete temp; // delete old node
        count--;
        return value;
    }

    int firstElement() {
        // look at front value
        if (isEmpty()) {
            cout << "Queue is empty. No first element."
                 << endl;
            return -1;
        }
        return front->data;
    }

    void clear() {
        // loop till empty to free nodes
        while (!isEmpty()) {
            dequeue();
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Queue (front to rear):";
        // start at front
        Node* temp = front;
        while (temp != nullptr) {
            cout << " " << temp->data;
            temp = temp->next; // go to next node
        }
        cout << endl;
    }
};

int main() {
    LinkedQueue q;

    // my student id digits
    int digits[] = {5,4,0,1,3,4}; //540134
    int n = 6; // number of digits

    for (int i = 0; i < n; i++) {
        q.enqueue(digits[i]);
    }
    q.display(); // show digits

    cout << "Size: " << q.size() << endl;
    // remove first two digits
    cout << "Dequeued: " << q.dequeue() << endl;
    cout << "Dequeued: " << q.dequeue() << endl;
    q.display(); // show rest
    // peek new front
    cout << "First element: " << q.firstElement() << endl;

    q.clear(); // free memory
    q.display();
    return 0;
}