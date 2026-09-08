#include <iostream>
using namespace std;

int mult(int, int);

int main(){
    // take inputs
    cout << "Enter first integer: ";
    int x;
    cin >> x;
    cout << "Enter second integer: ";
    int y;
    cin >> y;

    // call func
    int answer = mult(x,y);

    // output
    cout << x << " times " << y << " is " << answer;
}

int mult(int x, int y){

    bool neg = (x<0)^(y<0); // flag for negative

    if(x<0){x*=-1;} // ensure both positive for loop logic
    if(y<0){y*=-1;}

    int ans = 0;                // initialise answer
    for(int c = x; c > 0; c--){ // x number of times:
        ans += y;               // add y to answer
    }

    if(neg){ans*=-1;} // account for negativeness

    return ans;
}