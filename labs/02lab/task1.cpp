#include <iostream>
#include <math.h>
using namespace std;

int exp1(int);
double exp2(int);

int main(){
    for (int i = 4; i < 9; i++){
        cout << "expression 1, x = " << i << ", answer = ";
        cout << exp1(i) << endl;
    }
    cout << endl;

    for (int i = 4; i < 9; i++){
        cout << "expression 2, x = " << i << ", answer = ";
        cout << exp2(i) << endl;
    }
}

int exp1(int x){
    return (4*pow(x,3) + 5*pow(x,2) + 3*x + 2);
}

double exp2(int x){
    return (3*pow(x,2) + 7*x)/2 - 2*x/5;
}