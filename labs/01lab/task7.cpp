#include <iostream>
using namespace std;

string concatenate(string, string, string);

int main(){
    string a,b,c; // take 3 inputs

    cout << "Enter first  string: ";
    cin >> a;
    cout << "Enter second string: ";
    cin >> b;
    cout << "Enter third  string: ";
    cin >> c;

    string final = concatenate(a,b,c); // call func

    cout << "\nConcatenated string: \n" << final; // output
}

string concatenate(string a, string b, string c){
    string final = a+b+c; // concatenation
    int totalLength = final.length(); // final length of full string
    cout<<endl;

    for(int i = 0; i < totalLength; i++){ // print each letter of full string 
        cout << final[i] << endl;
    }
    cout << "\n" << totalLength << " characters in concatenated string.\n"; // print number of characters 

    return final;
}