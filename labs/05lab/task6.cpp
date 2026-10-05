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
    int pass = 0;
    for(int i = 0; i < n-1; i++){
        pass++;
        bool swapped = false;
        // first unsorted elem is default min
        int min = i; 

        for(int j = i+1; j < n; j++){
            if(arr[j] < arr[min]){ // if found new min
                min = j;           // update min
                swapped = true;
            }
        }

        cout << "Pass "<<pass<<
        ", smallest: "<<arr[min]<<", ";
        
        if(!swapped){cout << "not ";}
        cout << "swapped-> ";

        if(min!=i){ // if found new min
            int temp = arr[i];
            arr[i] = arr[min];
            arr[min] = temp;
        }

        printArray(arr, n);
    }
}



int main() {
int arr[100];
int n;
cout << "Enter number of elements: ";
cin >> n;

cout << "Enter " << n << " elements:" << endl;
for (int i = 0; i < n; i++) {
    cin >> arr[i];
}

bool isSorted = false; // becomes true after choice 3 or 4

int choice;
do {
cout << endl << "----- MENU -----" << endl;
cout << "1. Print array" << endl;
cout << "2. Linear search" << endl;
cout << "3. Bubble sort" << endl;
cout << "4. Selection sort" << endl;
cout << "5. Binary search" << endl;
cout << "0. Exit" << endl;
cout << "Enter your choice: ";
cin >> choice;

if (choice == 1) {
cout << "Array: ";
    printArray(arr, n);
}

else if(choice==2){
    cout << "Enter value to search: ";
    int search;
    cin >> search;

    int index;
    index = linearSearch(arr, n, search);
    if(index == -1){
        cout << search << " not found.\n";
    }
    else{
        cout << search << " found at index " << index << endl; 
    }
}

else if(choice == 3){
    bubbleSort(arr, n);
    isSorted = true;
}

else if(choice == 4){
    selectionSort(arr, n);
    isSorted = true;
}

else if(choice == 5){
    if(!isSorted){
        cout << "Array unsorted. "<<
                "Sort before using binary search"<<
                " with option 3 or 4.\n";
    }
    else{
        cout << "Enter value to search for: ";
        int search;
        cin >> search;

        int index = binarySearch(arr, n, search);
        
        if(index == -1){
            cout << "Value not found.\n";
        }
        else{
            cout <<search<<" found at index "<<index;
        }
    }
}

else if (choice == 0) {
    cout << "Goodbye!" << endl;
}

else {
    cout << "Invalid choice. Try again." << endl;
}

} while (choice != 0);
return 0;
}