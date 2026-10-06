#include <iostream>
using namespace std;

// Print all elements of the array on one line (already complete)
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// TASK 1: return the index of key, or -1 if key is not found
int linearSearch(int arr[], int n, int key) {
    for(int i = 0; i < n; i++){
        if(arr[i] == key){ // if found
            return i;      // return index
        }
    }
    return -1;    // if not found

}

// TASK 2: print every index where key is found, return the count
int countOccurrences(int arr[], int n, int key) {
    int count = 0;
    for(int i = 0; i < n; i++){
        if(arr[i] == key){ // if found
            cout<<"Key found at index: "<<i<<endl; // output index
            count++;
        }
    }
    return count;
}


// TASK 3: binary search on a SORTED array, print low, high and mid
int binarySearch(int arr[], int n, int key) {
    // write your code here
    return -1; // replace this line
}

// TASK 4(a): ascending bubble sort, print the array after every pass
    void bubbleSort(int arr[], int n) {
    // write your code hereCS250: Data Structures and Algorithms Page 9
}

// TASK 4(b): descending bubble sort
void bubbleSortDescending(int arr[], int n) {
    // write your code here
}

// TASK 5: ascending selection sort, print every pass
void selectionSort(int arr[], int n) {
    // write your code here
}



int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    int marks[100];
    cout << "Enter " << n << " marks:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> marks[i];
    }
    int key;
    cout << "Enter the marks to search: ";
    cin >> key;
    int count = countOccurrences(marks, n, key);
    if (count == 0)
        cout << key << " not found" << endl;
    else
        cout << key << " appears " << count << " times" << endl;
    return 0;
}