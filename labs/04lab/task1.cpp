#include <iostream>
using namespace std;

// node
class ListNode {
    public:
        int data;       // value stored at node
        ListNode* next; // addy of next node
};

// list
class LinkedList {
    public:
        ListNode* start; // addy of first node
        ListNode* end;   // addy of last node
        ListNode* loc;   // node that holds the value
        ListNode* ploc;  // node previous to loc

    LinkedList(){
        start = nullptr;
        end = nullptr;
        loc = nullptr;
        ploc = nullptr;
    }

    bool IsEmpty(){
        // task 2
        return false; // to replace
    }

    void InsertAtFront(int value){
        // task 2
    }

    void PrintList(){
        // task 2
    }

    void InsertAtEnd(int value){
        // task 3
    }

    void Search(int value){
        // task 4
    }

    void InsertSorted(int value){
        // task 5
    }

    void Delete(int value){
        // task 6
    }

    void DestroyList(){
        // task 7
    }
};


int main(){
    ListNode* first = new ListNode();
    ListNode* second = new ListNode();
    ListNode* third = new ListNode();

    first->data = 12;
    first->next = second;

    second->data = 99;
    second->next = third;

    third->data = 37;
    third->next = nullptr;

    ListNode* temp = first;
    while (temp!=nullptr){
        cout << temp->data << " ";
        temp = temp->next;
    }

    delete first;
    delete second;
    delete third;

    return 0;
}