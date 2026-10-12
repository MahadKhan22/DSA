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
            cout << "List: ";
            ListNode* temp = tail;
            while(temp!=nullptr){
                cout << temp->data << " <-> ";
                temp = temp->prev;
            }
            cout << "NULL\n";
        }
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
    DoublyLinkedList list; // empty list (constructor runs)
    cout << boolalpha; // print true/false, not 1/0
    cout << "Is the list empty? " << list.IsEmpty() << endl;
    list.PrintList(); // prints the empty message
    list.InsertAtFront(30);
    list.InsertAtFront(20);
    list.InsertAtFront(10);
    list.PrintList(); // first to last
    list.PrintBackward(); // last to first
    cout << "Is the list empty? " << list.IsEmpty() << endl;
    return 0;
}