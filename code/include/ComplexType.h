#ifndef COMPLEX_TYPE_H
#define COMPLEX_TYPE_H

#include <string>
#include <iostream>

struct ComplexType {
    int id;
    std::string name;
    double value;
    
    ComplexType() : id(0), name(""), value(0.0) {}
    
    ComplexType(int id, const std::string& name, double value)
        : id(id), name(name), value(value) {}
    
    ComplexType(const ComplexType& other)
        : id(other.id), name(other.name), value(other.value) {}
    
    ComplexType& operator=(const ComplexType& other) {
        if (this != &other) {
            id = other.id;
            name = other.name;
            value = other.value;
        }
        return *this;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& obj) {
        os << "ComplexType{id=" << obj.id 
           << ", name=\"" << obj.name 
           << "\", value=" << obj.value << "}";
        return os;
    }
    
    bool operator==(const ComplexType& other) const {
        return id == other.id && name == other.name && value == other.value;
    }
};

#endif

