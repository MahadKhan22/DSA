#include <iostream>
using namespace std;

struct node {                           // one node of the tree
    int data;                           // the value
    int count;                          // number of children
    node** next;                        // array of POINTERS to children
};

node* createNode(int data, int count) { // make a node
    node* n = new node;                 // reserve memory for the node
    n->data = data;                     // store the value
    n->count = count;                   // remember how many children
    if (count > 0)                      // will it have children?
        n->next = new node*[count];     // array of child pointers
    else                                // a leaf
        n->next = nullptr;              // no array needed
    return n;                           // give back its address
}

void printTree(node* n, int depth) {    // print n and everything below it
    for (int i = 0; i < depth; i++)     // deeper nodes move right
        cout << "    ";                 // 4 spaces per level
    cout << n->data << endl;            // print this node
    for (int i = 0; i < n->count; i++)  // each child
        printTree(n->next[i], depth + 1); // one level deeper
}

int main() {                            // program starts here
    node* root = createNode(91, 3);     // root with 3 children
    root->next[0] = createNode(4, 2);   // 4 has 2 children
    root->next[1] = createNode(8, 1);   // 8 has 1 child
    root->next[1]->next[0] = createNode(30, 0); // 30 is a leaf node
    root->next[2] = createNode(12, 0);  // 12 is a leaf
    root->next[0]->next[0] = createNode(20, 0); // 20 is a leaf
    root->next[0]->next[1] = createNode(50, 0); // 50 is a leaf
    printTree(root, 0);                 // the root is at depth 0
    return 0;                           // program ended normally
}
