#ifndef INDEXED_MAX_HEAP_H
#define INDEXED_MAX_HEAP_H

#include <vector>

// ---------------------------------------------------------------
// IndexedMaxHeap
// a binary max-heap of cell ids, ordered by key[cell].
// std::priority_queue CANT do decreaseKey (you cant reach inside it),
// which the proposal needs for Tier 2, so we wrote our own.
// the trick is the pos[] array: pos[cell] = where that cell is in heap[],
// so we can find it in O(1) and then sift it up/down in O(log V).
//
// used in: ProbabilitySolver (Tier 2) to always know the highest-weight cell
// ---------------------------------------------------------------
class IndexedMaxHeap {
public:
    // builds the heap from scratch from all the keys, O(V) (bottom-up heapify)
    void build(const std::vector<double>& keys);

    int top() const { return heap[0]; }           // cell with the biggest key, O(1)
    double topKey() const { return key[heap[0]]; }
    double getKey(int item) const { return key[item]; }
    int size() const { return (int)heap.size(); }
    bool empty() const { return heap.empty(); }

    // O(log V). decreaseKey sifts down, increaseKey sifts up.
    void decreaseKey(int item, double newKey);
    void increaseKey(int item, double newKey);
    void changeKey(int item, double newKey);    // calls whichever one is needed

    size_t memoryBytes() const {
        return heap.capacity() * sizeof(int) + pos.capacity() * sizeof(int) + key.capacity() * sizeof(double);
    }

private:
    std::vector<int> heap;     // heap[i] = cell id
    std::vector<int> pos;      // pos[cell] = index in heap
    std::vector<double> key;   // key[cell]

    bool better(int a, int b) const;   // is cell a "bigger" than cell b
    void siftUp(int i);
    void siftDown(int i);
    void swapNodes(int i, int j);
};

#endif
