#include <iostream>
using namespace std;

// One node of the list
class ListNode {
    public:
        int data; // the value stored in this node
        ListNode* next = nullptr; // address of the next node (nullptr at the end)
        ListNode* prev = nullptr; // address of the previous node (nullptr at the front)
};


// The list itself
class DoublyLinkedList {
    public:
        ListNode* head; // address of the first node
        ListNode* tail; // address of the last node
        ListNode* loc; // used by Search(): node that holds the value
        ListNode* ploc; // used by Search(): node just before loc
 
    // Constructor: an empty list has no nodes, so every pointer is nullptr
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        loc = nullptr;
        ploc = nullptr;
    }

    bool IsEmpty() {
        return head==nullptr;
        return false; // replace this line
    }

    void InsertAtFront(int value) {
        ListNode* newNode = new ListNode;
        newNode->data = value;
        if(IsEmpty()){
            head = newNode;
            tail = newNode;
        }else{
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    void PrintList() {
        if(IsEmpty()){
            cout << "List is empty.\n";
        }else{
            cout << "List: ";
            ListNode* temp = head;
            while(temp!=nullptr){
                cout << temp->data << " <-> ";
                temp = temp->next;
            }
            cout << "NULL\n";
        }
    }

    void PrintBackward() {
        if(IsEmpty()){
            cout << "List is empty.\n";
        }else{
            cout << "Backward: ";
            ListNode* temp = tail;
            while(temp!=nullptr){
                cout << temp->data << " <-> ";
                temp = temp->prev;
            }
            cout << "NULL\n";
        }
    }

    void InsertAtEnd(int value) {
        ListNode* newNode = new ListNode;
        newNode->data = value;
        if(IsEmpty()){
            head = newNode;
            tail = newNode;
        }else{
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
    }

    int DeleteFront() {
        return -1;
    }

    int DeleteLast() {
        return -1;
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
DoublyLinkedList list; // empty list
list.InsertAtEnd(5); // first insert into empty list
list.InsertAtEnd(15);
list.InsertAtEnd(25);
list.PrintList(); // first to last
list.InsertAtFront(1); // mix both insert functions
list.PrintList(); // first to last
list.PrintBackward(); // checks every prev link
cout << "First value: " << list.head->data << endl;
cout << "Last value: " << list.tail->data << endl;
return 0;
}