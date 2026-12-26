#include <iostream>
using namespace std;

const int MAX = 5; // max 5 items in queue

class CircularQueue {
private:
    int arr[MAX]; // array to store items
    int front;    // first item index
    int rear;     // last item index
    int count;    // total number of items

public:
    CircularQueue() { // empty queue setup
        front = 0;
        rear = -1;
        count = 0;
    }

    // check if count is zero
    bool isEmpty() { return count == 0; }

    // check if max limit reached
    bool isFull() { return count == MAX; }

    // return total items
    int size() { return count; }

    void enqueue(int value) {
        // print error if full and stop
        if (isFull()) {
            cout << "Queue is full. Cannot enqueue "
                 << value << endl;
            return;
        }
        // move rear and wrap around
        rear = (rear + 1) % MAX;
        arr[rear] = value; // put value in array
        count++;           // increase item count
    }

    int dequeue() {
        // error if empty
        if (isEmpty()) {
            cout << "Queue is empty. Nothing to dequeue."
                 << endl;
            return -1;
        }
        // save first value to return
        int removed = arr[front];
        front = (front + 1) % MAX; // move front and wrap around
        count--;                   // decrease count
        return removed;
    }

    int firstElement() {
        // just read first item
        if (isEmpty()) {
            cout << "Queue is empty. No first element."
                 << endl;
            return -1;
        }
        return arr[front];
    }

    void clear() {
        // reset variables to clear queue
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
        // loop through items and wrap index
        for (int i = 0; i < count; i++) {
            cout << arr[(front + i) % MAX] << " ";
        }
        // print pointers to show wrapping
        cout << "[front = " << front
             << ", rear = " << rear << "]" << endl;
    }
};

int main() {
    CircularQueue q;

    q.enqueue(10); // index 0
    q.enqueue(20); // index 1
    q.enqueue(30); // index 2
    q.enqueue(40); // index 3
    q.enqueue(50); // index 4 queue is full
    q.enqueue(60); // full so it fails
    q.display();

    cout << "Dequeued: " << q.dequeue() << endl; // remove 10
    cout << "Dequeued: " << q.dequeue() << endl; // remove 20
    q.display(); // index 0 and 1 are free

    q.enqueue(60); // rear wraps to 0
    q.enqueue(70); // index 1
    q.display();   // full again

    cout << "First element: " << q.firstElement() << endl;

    q.clear();
    q.display();

    q.dequeue(); // try to dequeue empty
    return 0;
}