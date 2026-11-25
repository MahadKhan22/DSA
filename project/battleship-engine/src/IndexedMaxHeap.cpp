#include "IndexedMaxHeap.h"

using namespace std;

// ties are broken by the smaller cell id so the results are deterministic
// (otherwise two runs could pick different cells with equal weight)
bool IndexedMaxHeap::better(int a, int b) const {
    if (key[a] != key[b]) return key[a] > key[b];
    return a < b;
}

void IndexedMaxHeap::swapNodes(int i, int j) {
    int tmp = heap[i];
    heap[i] = heap[j];
    heap[j] = tmp;
    pos[heap[i]] = i;
    pos[heap[j]] = j;
}

void IndexedMaxHeap::siftUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (better(heap[i], heap[parent])) {
            swapNodes(i, parent);
            i = parent;
        } else break;
    }
}

void IndexedMaxHeap::siftDown(int i) {
    int sz = heap.size();
    while (true) {
        int l = 2 * i + 1, r = 2 * i + 2;
        int best = i;
        if (l < sz && better(heap[l], heap[best])) best = l;
        if (r < sz && better(heap[r], heap[best])) best = r;
        if (best == i) break;
        swapNodes(i, best);
        i = best;
    }
}

void IndexedMaxHeap::build(const vector<double>& keys) {
    key = keys;
    int sz = keys.size();
    heap.resize(sz);
    pos.resize(sz);
    for (int i = 0; i < sz; i++) { heap[i] = i; pos[i] = i; }
    // bottom-up heapify: start from the last parent and sift down. this is O(V)
    // not O(V log V) (we learned this in class, the proof is the sum thing)
    for (int i = sz / 2 - 1; i >= 0; i--) siftDown(i);
}

void IndexedMaxHeap::decreaseKey(int item, double newKey) {
    key[item] = newKey;
    siftDown(pos[item]);
}

void IndexedMaxHeap::increaseKey(int item, double newKey) {
    key[item] = newKey;
    siftUp(pos[item]);
}

void IndexedMaxHeap::changeKey(int item, double newKey) {
    if (newKey < key[item]) decreaseKey(item, newKey);
    else increaseKey(item, newKey);
}
