#ifndef COMPLEX_TYPE_H
#define COMPLEX_TYPE_H

#include <string>
#include <iostream>

struct ComplexType {
    int id;
    std::string name;
    double value;
    
    ComplexType();
    ComplexType(int id, const std::string& name, double value);
    ComplexType(const ComplexType& other);
    ComplexType& operator=(const ComplexType& other);
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& obj);
    
    bool operator==(const ComplexType& other) const;
};

#endif
