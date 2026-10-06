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

        // show update
        cout << "Step " << step << 
            ": left = " << left << 
            ", right = " << right << 
            ", mid = " << mid << 
            ", arr[mid] = " << 
            arr[mid] << endl;
    }

    // not found
    return -1; 
}

// TASK 4(a): ascending bubble sort, print the array after every pass
void bubbleSort(int arr[], int n) {
    int pass = 0;
    int counter = 0;
    
    // outer loop
    for(int i = 0; i < n-1; i++){
        bool swapped = false;
        pass++;

        // inner loop
        for(int j = 0; j < n-i-1; j++){
            if(arr[j] > arr[j+1]){
                int temp = arr[j+1];
                arr[j+1] = arr[j];
                arr[j] = temp;
                swapped = true;
                counter++;
            }
        }

        // if swap occured: print array
        cout << "After pass " << pass << ": ";
        printArray(arr, n);

        if(!swapped){ // if no swap occured: done
            cout << "No swap in this pass: Array is sorted\n";
            break;
        }
    }
    cout << "Swaps: "<<counter;    
}

// TASK 4(b): descending bubble sort
void bubbleSortDescending(int arr[], int n) {
    int pass = 0;
    
    // outer loop
    for(int i = 0; i < n-1; i++){
        bool swapped = false;
        pass++;

        // inner loop
        for(int j = 0; j < n-i-1; j++){
            if(arr[j] < arr[j+1]){
                int temp = arr[j+1];
                arr[j+1] = arr[j];
                arr[j] = temp;
                swapped = true;
            }
        }
    }
}

// TASK 5: ascending selection sort, print every pass
void selectionSort(int arr[], int n) {
    // write your code here
}



int main() {
    int a[] = {5, 3, 8, 1, 2};
    cout << "Original: ";
    printArray(a, 5);
    bubbleSort(a, 5);

    int b[] = {1, 2, 3, 4, 5};
    cout << endl << "Original: ";
    printArray(b, 5);
    bubbleSort(b, 5);

    int c[] = {5, 3, 8, 1, 2};
    bubbleSortDescending(c, 5);
    cout << endl << "Descending: ";
    printArray(c, 5);
    return 0;
}