#include <iostream>
using namespace std;

struct Node {
    char data;
    int count;                          // number of children
    Node** children;                    // array of pointers to children
    Node* parent;
};

Node* createNode(char data, int count) {
    Node* n = new Node;
    n->data = data;
    n->count = count;                   // how many children it will have
    n->children = (count > 0) ? new Node*[count] : nullptr;
    n->parent = nullptr;                // no parent yet
    return n;
}

void setChild(Node* parent, int i, Node* child){
    parent->children[i] = child;
    child->parent = parent;
}

void printTree(Node* n, int depth) {    // print n and everything below it
    for (int i = 0; i < depth; i++)     // deeper nodes move right
        cout << "    ";                 // 4 spaces per level
    cout << n->data << endl;            // print this node
    for (int i = 0; i < n->count; i++)  // each child
        printTree(n->children[i], depth + 1); // one level deeper
}

void printFamily(Node* n){
    cout << n->data << ": Parent ";
    if(n->parent == nullptr) 
        cout << "none";
    else 
        cout << n->parent->data;

    cout << ", Children: ";

    if(n->count == 0) cout << "none";
    else {
        for(int i = 0; i < n->count; i++){
            cout << n->children[i]->data;
        }
        cout << endl;
    }
}

int depth(Node* n){
    Node* temp = n;
    int count = 0;
    while(temp->parent != nullptr){
        count++;
        temp = temp->parent;
    }
    return count;
}

int height(Node* n){
    if(n->count == 0)
        return 0;
    else{
        int maxChildHeight = 0;
        for(int i = 0; i < n->count; i++){
            int thisHeight = height(n->children[i]);
            if(thisHeight > maxChildHeight){
                maxChildHeight = thisHeight;
            }
        }
        return (1 + maxChildHeight);
    }
}

int countNodes(Node* n){
    int eh = 0;
    for(int i = 0; i<n->count; i++){
        eh += countNodes(n->children[i]);
    }
    return (1 + eh);{
        if(countNodes(n) == 0) return 1;
        int sum = 0;
        for(int i = 0; i<n->count; i++){
            sum += 
        }
    }
}

int countLeaves(Node* n){
    if(countNodes(n) == 0) return 1;
    int sum = 0;
    for(int i = 0; i<n->count; i++){
        sum += 
    }
}


int main() {
    Node* A = createNode('A', 2);
    Node* B = createNode('B', 1);
    Node* C = createNode('C', 2);
    Node* D = createNode('D', 0);
    Node* E = createNode('E', 2);
    Node* F = createNode('F', 0);
    Node* G = createNode('G', 0);
    Node* H = createNode('H', 0);
    setChild(A, 0, B);
    setChild(A, 1, C);
    setChild(B, 0, D);
    setChild(C, 0, E);
    setChild(C, 1, F);
    setChild(E, 0, G);
    setChild(E, 1, H);

    printTree(A, 0);
    cout << endl;
    printFamily(A);
    printFamily(C);
    printFamily(E);
    printFamily(G);
    cout << "\nHeight of C = "<< height(C);
    return 0;
}
