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
            cout << "Key found at index: " << i << endl; // output index
            count++;
        }
    }
    return count;
}


// TASK 3: binary search on a SORTED array, print low, high and mid
int binarySearch(int arr[], int n, int key) {
    int left = 0;
    int right = n-1;
    int step = 0;
    while (left<=right){ // just one val left
        step++;
        int mid = (left+right)/2; // middle index (round up)
        if (arr[mid]==key)
            {return mid;} // found here!
        else if(key > arr[mid]) // val on right
            {left = mid + 1;}
        else                    // val on left
            {right = mid - 1;}

        // show trace
        cout << "Step " << step << ": low = " << left <<
         ", high = " << right << ", mid = " << mid <<
         ", arr[mid] = " << arr[mid] << endl;
    }
    return -1;  // not found 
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
    int arr[] = {2, 3, 5, 8, 9, 12, 15, 20};
    int n = 8;
    cout << "Searching 15" << endl;
    int index = binarySearch(arr, n, 15);
    if (index != -1)
        cout << "15 found at index " << index << endl;
    else
        cout << "15 not found" << endl;
    
    cout << endl << "Searching 4" << endl;
    index = binarySearch(arr, n, 4);
    if (index != -1)
        cout << "4 found at index " << index << endl;
    else
        cout << "4 not found" << endl;
    return 0;
}