#include "DB/Property.h"

#include <iostream>

void globalFunction(const int v) {
    std::cout << "[globalFunction] Value changed to " << v << std::endl;
}

int main() {
    std::cout << ">> Example program using the DataBinding library ..." << std::endl;

    // Example of binding a function to a property changes. In other works, when the property data changes, the function is called.
    DB::Int x;
    x.bind(globalFunction);
    x.set(1);
    x.set(2);
    x.set(3);

    // Same as above but calling a method of an object
    class Object {
    public:
        void method(const int v) {
            std::cout << "[Object] Value changed to " << v << std::endl;
        }
    };
    Object obj;
    x.bind(&obj, &Object::method);
    x.set(1);
    x.set(2);
    x.set(3);

    Object* objPtr = new Object();
    x.bind(objPtr, &Object::method);
    x.set(4);
    x.set(5);
    x.set(6);

    // Same as above but calling a lambda function
    DB::Int i;
    i.bind([](const int v) { std::cout << "[i] Value changed to " << v << std::endl; });
    i.set(1);
    i.set(2);
    i.set(3);

    // Example of binding a property data to another property data. In other works, when the property data changes, the other property data is updated.
    DB::Int j;
    j.bind(i);
    j.set(4);
    j.set(5);
    j.set(6);

    // Example of binding a property data to another property data but with different data types
    DB::String s;
    s.bind(i, [](const std::string& w) { return static_cast<int>(w.length()); });
    s.set("Hello");
    s.set("darling");
    s.set("!");

    // Example of connecting a function to the emit method.
    DB::Double d;
    d.connect([](const double v) { std::cout << "[d] Value changed to " << v << std::endl; });
    d.set(1.234);
    std::cout << ">> d value has been changed, emitting it ... " << std::endl;
    d.emit();

    // Example of using propoerties of custom classes. It is necessary they implement a default constructor and comparission methods
    class CustomClass {
    public:
        CustomClass() {}
        CustomClass(int v) : value(v) {}
        
        bool operator==(const CustomClass& other) const {
            return value == other.value;
        }
        
        bool operator!=(const CustomClass& other) const {
            return !(*this == other);
        }
        
        int value;
    };
    DB::Property<CustomClass> cc;
    cc.bind([](const CustomClass& cc) { std::cout << "[cc] Value changed to " << cc.value << std::endl; });
    cc.set(CustomClass(1));
    cc.set(CustomClass(2));
    cc.set(CustomClass(3));

    class Object1 {
    public:
        void method(const CustomClass& c) {
            std::cout << "[Object1] Value changed to " << c.value << std::endl;
        }
    };
    Object1 obj1;
    cc.bind(&obj1, &Object1::method);
    cc.set(CustomClass(4));
    cc.set(CustomClass(5));
    cc.set(CustomClass(6));

    return 0;
}
