#include "ComplexType.h"

ComplexType::ComplexType() : id(0), name(""), value(0.0) {}

ComplexType::ComplexType(int id, const std::string& name, double value)
    : id(id), name(name), value(value) {}

ComplexType::ComplexType(const ComplexType& other)
    : id(other.id), name(other.name), value(other.value) {}

ComplexType& ComplexType::operator=(const ComplexType& other) {
    if (this != &other) {
        id = other.id;
        name = other.name;
        value = other.value;
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const ComplexType& obj) {
    os << "ComplexType{id=" << obj.id 
       << ", name=\"" << obj.name 
       << "\", value=" << obj.value << "}";
    return os;
}

bool ComplexType::operator==(const ComplexType& other) const {
    return id == other.id && name == other.name && value == other.value;
}
