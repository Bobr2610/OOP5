#include <iostream>
#include <iomanip>
#include "MapMemoryResource.h"
#include "ForwardList.h"
#include "ComplexType.h"

void demonstrateSimpleType() {
    std::cout << "\nWorking with integers:\n" << std::endl;
    
    MapMemoryResource memory_resource;
    ForwardList<int> list(&memory_resource);
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(40);
    list.push_back(50);
    
    std::cout << "Added elements: ";
    for (const auto& item : list) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    list.push_front(5);
    std::cout << "Added 5 to front: ";
    for (const auto& item : list) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    for (auto it = list.begin(); it != list.end(); ++it) {
        *it *= 2;
    }
    std::cout << "Multiplied by 2: ";
    for (const auto& item : list) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    list.pop_front();
    std::cout << "Removed first: ";
    for (const auto& item : list) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Allocated blocks: " << memory_resource.allocated_count() << std::endl;
    std::cout << "Free blocks: " << memory_resource.free_count() << std::endl;
    
    list.clear();
    std::cout << "Cleared list. Size: " << list.size() << std::endl;
}

void demonstrateComplexType() {
    std::cout << "\nWorking with complex types:\n" << std::endl;
    
    MapMemoryResource memory_resource;
    ForwardList<ComplexType> list(&memory_resource);
    
    list.push_back(ComplexType(1, "First", 10.5));
    list.push_back(ComplexType(2, "Second", 20.7));
    list.push_back(ComplexType(3, "Third", 30.9));
    list.push_back(ComplexType(4, "Fourth", 40.1));
    
    std::cout << "List:" << std::endl;
    for (const auto& item : list) {
        std::cout << "  " << item << std::endl;
    }
    
    list.push_front(ComplexType(0, "Zero", 0.0));
    std::cout << "\nAdded to front:" << std::endl;
    for (const auto& item : list) {
        std::cout << "  " << item << std::endl;
    }
    
    for (auto it = list.begin(); it != list.end(); ++it) {
        it->value *= 2.0;
        it->name += "_modified";
    }
    std::cout << "\nModified via iterator:" << std::endl;
    for (const auto& item : list) {
        std::cout << "  " << item << std::endl;
    }
    
    std::cout << "\nFront: " << list.front() << std::endl;
    std::cout << "Back: " << list.back() << std::endl;
    
    std::cout << "\nAllocated blocks: " << memory_resource.allocated_count() << std::endl;
    std::cout << "Free blocks: " << memory_resource.free_count() << std::endl;
    
    list.pop_front();
    std::cout << "\nRemoved first. Free blocks: " << memory_resource.free_count() << std::endl;
    
    list.push_back(ComplexType(5, "Fifth", 50.3));
    std::cout << "Added new element. Free blocks: " << memory_resource.free_count() << std::endl;
}

void demonstrateIterator() {
    std::cout << "\nIterator demonstration:\n" << std::endl;
    
    MapMemoryResource memory_resource;
    ForwardList<int> list(&memory_resource);
    
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    list.push_back(4);
    list.push_back(5);
    
    std::cout << "Using iterator: ";
    for (auto it = list.begin(); it != list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Using range-based for: ";
    for (const auto& item : list) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    auto it1 = list.begin();
    auto it2 = list.begin();
    std::cout << "\nTwo iterators at start: " << (it1 == it2 ? "equal" : "not equal") << std::endl;
    
    ++it1;
    std::cout << "Moved first. Equal: " << (it1 == it2 ? "yes" : "no") << std::endl;
    std::cout << "Values: first=" << *it1 << ", second=" << *it2 << std::endl;
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "OOP Lab 5: Forward List with Custom Memory Resource\n" << std::endl;
    
    try {
        demonstrateSimpleType();
        demonstrateComplexType();
        demonstrateIterator();
        
        std::cout << "\nAll tests completed successfully!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
