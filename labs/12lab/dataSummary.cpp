#include "common.h"

Record recs[MAX_RECORDS];

int main(){
    string file = "D4_shop_barcodes.csv";
    int n = loadDataset(file, recs);

    int smallest = recs[0].key; // start w first
    int largest = recs[0].key; 

    int count[10] = {0,0,0,0,0,0,0,0,0,0};

    for(int i = 0; i < n; i++){
        int thisKey = recs[i].key; 
        count[thisKey%10]++;        // inc count for this last digit
        if(thisKey < smallest)       
            smallest = recs[i].key;     
        if(thisKey > largest)
            largest = recs[i].key;
    }

    int range = largest - smallest + 1;

    cout << "Number of records: " << n << endl;
    cout << "Smallest key: " << smallest << endl;
    cout << "Largest key: " << largest << endl;
    cout << "Range: " << range << endl;
    cout << "\nFirst 10 keys: \n";
    for(int i = 0; i < 10; i++)
        cout << recs[i].key << endl;

    cout << "\nCount of ending digit: \n";
    for(int i = 0; i < 10; i++)
        cout << i << ": " << count[i] << endl;

    return 0;
}