#include <iostream>
using namespace std;
 
class Complex
{
private:
    double real;
    double imag;

public:
    Complex()                       // default constructor
    {
        real = 0.0;
        imag = 0.0;
    }
 
    Complex(double r, double i)     // parameterized constructor
    {
        real = r;
        imag = i;
    }
 
    void setReal(double r) { real = r; }
    void setImag(double i) { imag = i; }
 
    double getReal() { return real; }
    double getImag() { return imag; }
 
    Complex add(Complex c)
    {
        Complex temp;
        temp.real = real + c.real;
        temp.imag = imag + c.imag;
        return temp;
    }
 
    void display()
    {
        cout << real << " + " << imag << "i" << endl;
    }
};
 
int main()
{
    Complex c;
    cout << "c = ";
    c.display();
 
    Complex c1(3.0, 4.0);
    Complex c2(1.5, 2.5);
 
    cout << "c1 = ";
    c1.display();
    cout << "c2 = ";
    c2.display();
 
    Complex c3 = c1.add(c2);
    cout << "c3 (c1 + c2) = ";
    c3.display();
 
    return 0;
}

