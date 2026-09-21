#include <iostream>

class Rectangle{
    double length;
    double width;
    public:

    // constructors
    Rectangle()                   { length = 1.0; width = 1.0; } // default
    Rectangle(double l, double w) { length = l; width = w; }     // parameterized

    // setters
    int setLength(double l)       { length = l; return 0;}
    int setWidth(double w)        { width  = w; return 0;}

    // getters
    double getLength() { return length; }
    double getWidth()  { return width;  }

    // methods
    double area() { return length*width; }
    int display() { std::cout 
        << "Length: " << getLength()
        << " Width: " << getWidth()
        << " Area:  " << area() << std::endl;
        return 0;
    }

};


int main(){
    Rectangle r1;
    Rectangle r2(4.0, 2.5);
    Rectangle r3(10.0, 3.0);

    r1.display();
    r2.display();
    r3.display();

    r1.setWidth(5.0);
    r1.display();

    return 0;
}
