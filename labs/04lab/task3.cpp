#include <iostream>
using namespace std;

// node
class ListNode {
    public:
        int data;       // value stored at node
        ListNode* next = nullptr; // addy of next node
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
        if (start == nullptr){
            return true;
        }
        return false;   
    }

    void InsertAtFront(int value){
        ListNode* newnode = new ListNode();
        newnode->data = value; // put data in
        newnode->next = start; // point to the old first elem
        start = newnode;       // this is the new first elem
        if (end == nullptr){   // if no other nodes already there:
            end = newnode;         // this elem is also the tail.
        }
    }

    void PrintList(){
        if (start == nullptr){    // if empty
            cout << "List is empty.\n";
        }
        else{
            ListNode* temp = start;
            while(temp != nullptr){
                cout << temp->data << " -> ";
                temp = temp->next;
            }
            cout << "NULL" << endl;
        }
    }

    void InsertAtEnd(int value){
        ListNode* newnode = new ListNode();
        newnode->data = value;

        if(start == nullptr){   // if empty
            start = newnode;    // its the start node
            end = newnode;      // and the end node as well
        }
        else{
            end->next = newnode;
            end = newnode;
        }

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
    LinkedList list;
    list.InsertAtEnd(5);
    list.InsertAtEnd(15);
    list.InsertAtEnd(25);
    list.PrintList();

    list.InsertAtFront(1);
    list.PrintList();

    cout << "First value: " << list.start->data << endl;
    cout << "Last value: " << list.end->data << endl;
    return 0;
}