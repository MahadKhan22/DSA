#include <iostream>
using namespace std;

// One node of the list
class ListNode {
    public:
        int data; // the value stored in this node
        ListNode* next; // address of the next node (nullptr at the end)
        ListNode* prev; // address of the previous node (nullptr at the front)
};


// The list itself
class DoublyLinkedList {
    public:
        ListNode* start; // address of the first node
        ListNode* last; // address of the last node
        ListNode* loc; // used by Search(): node that holds the value
        ListNode* ploc; // used by Search(): node just before loc
 
    // Constructor: an empty list has no nodes, so every pointer is nullptr
    DoublyLinkedList() {
        start = nullptr;
        last = nullptr;
        loc = nullptr;
        ploc = nullptr;
    }

    bool IsEmpty() {
        // TASK 2: write your code here
        return false; // replace this line
    }

    void InsertAtFront(int value) {
        // TASK 2: write your code here
    }

    void PrintList() {
        // TASK 2: write your code here
    }

    void PrintBackward() {
        // TASK 2: write your code here
    }

    void InsertAtEnd(int value) {
        // TASK 3: write your code here
    }

    int DeleteFront() {
        // TASK 4: write your code here
        return -1; // replace this line
    }

    int DeleteLast() {
        // TASK 4: write your code here
        return -1; // replace this line
    }

    void Search(int value) {
        // TASK 5: write your code here
    }

    void InsertSorted(int value) {
        // TASK 6: write your code here
    }

    void Delete(int value) {
        // TASK 7: write your code here
    }

    void DestroyList() {
        // TASK 8: write your code here
    }

    // TASK 9: add operator<< here

};


int main() {
    ListNode* n1 = new ListNode;
    ListNode* n2 = new ListNode;
    ListNode* n3 = new ListNode;

    n1->data = 12;
    n2->data = 99;
    n3->data = 37;

    n1->next = n2;
    n2->next = n3;
    n3->next = nullptr;

    n3->prev = n2;
    n2->prev = n1;
    n1->prev = nullptr;

    cout << "Forward:  ";
    ListNode* temp = n1;
    while(temp != nullptr){ // til end node
        cout<<temp->data<<" <-> "; // print data
        temp = temp->next; // move to next node
    }cout << "NULL";

    cout << "\nBackward: ";
    temp = n3;
    while(temp != nullptr){ // til start node
        cout << temp->data << " <-> "; // print data
        temp = temp->prev; // move to prev node
    }cout << "NULL";


    // Each task gives you a main() to test your functions.
    return 0;
}