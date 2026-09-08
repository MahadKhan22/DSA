#include <iostream>
using namespace std;

int main(){
    cout << "enter  first number: ";
    double x;
    cin >> x;
    cout << "enter second number: ";
    double y;
    cin >> y;

    if(x>0 && y>0)       {cout << "Both numbers are positive";}
    else if(x<0 && y<0)  {cout << "Both numbers are negative";}
    else if(x==0 && y==0){cout << "Both numbers are zero";}
    else if(x==0 || y==0){cout << "Atleast one number is zero";}
    else                 {cout << "One number is positive and the other number is negative";}
}
