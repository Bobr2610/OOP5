#include <gtest/gtest.h>
#include "MapMemoryResource.h"
#include "ForwardList.h"
#include "ComplexType.h"
#include <algorithm>

TEST(MapMemoryResourceTest, AllocationAndDeallocation) {
    MapMemoryResource mr;
    std::pmr::polymorphic_allocator<int> alloc(&mr);
    
    int* ptr = alloc.allocate(1);
    EXPECT_EQ(mr.allocated_count(), 1);
    EXPECT_EQ(mr.free_count(), 0);
    
    alloc.deallocate(ptr, 1);
    EXPECT_EQ(mr.allocated_count(), 0);
    EXPECT_EQ(mr.free_count(), 1);
}

TEST(MapMemoryResourceTest, MemoryReuse) {
    MapMemoryResource mr;
    std::pmr::polymorphic_allocator<int> alloc(&mr);
    
    int* ptr1 = alloc.allocate(1);
    alloc.deallocate(ptr1, 1);
    EXPECT_EQ(mr.free_count(), 1);
    
    int* ptr2 = alloc.allocate(1);
    EXPECT_EQ(mr.allocated_count(), 1);
    EXPECT_EQ(mr.free_count(), 0);
    
    alloc.deallocate(ptr2, 1);
}

TEST(ForwardListIntTest, BasicOperations) {
    MapMemoryResource mr;
    ForwardList<int> list(&mr);
    
    EXPECT_TRUE(list.empty());
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 30);
    
    list.push_front(5);
    EXPECT_EQ(list.front(), 5);
    
    list.pop_front();
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front(), 10);
}

TEST(ForwardListIntTest, Iterator) {
    MapMemoryResource mr;
    ForwardList<int> list(&mr);
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    
    std::vector<int> values;
    for (const auto& val : list) {
        values.push_back(val);
    }
    EXPECT_EQ(values, std::vector<int>({10, 20, 30}));
    
    for (auto it = list.begin(); it != list.end(); ++it) {
        *it *= 2;
    }
    EXPECT_EQ(list.front(), 20);
    EXPECT_EQ(list.back(), 60);
}

TEST(ForwardListIntTest, Clear) {
    MapMemoryResource mr;
    ForwardList<int> list(&mr);
    
    list.push_back(10);
    list.push_back(20);
    list.clear();
    
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(ForwardListComplexTypeTest, BasicOperations) {
    MapMemoryResource mr;
    ForwardList<ComplexType> list(&mr);
    
    list.push_back(ComplexType(1, "First", 10.5));
    list.push_back(ComplexType(2, "Second", 20.7));
    
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.front().id, 1);
    EXPECT_EQ(list.front().name, "First");
    EXPECT_EQ(list.back().id, 2);
}

TEST(ForwardListComplexTypeTest, Iterator) {
    MapMemoryResource mr;
    ForwardList<ComplexType> list(&mr);
    
    list.push_back(ComplexType(1, "First", 10.5));
    list.push_back(ComplexType(2, "Second", 20.7));
    
    auto it = list.begin();
    EXPECT_EQ(it->id, 1);
    EXPECT_EQ(it->name, "First");
    
    ++it;
    EXPECT_EQ(it->id, 2);
    
    list.begin()->value *= 2.0;
    EXPECT_DOUBLE_EQ(list.front().value, 21.0);
}

TEST(ForwardListComplexTypeTest, MemoryReuse) {
    MapMemoryResource mr;
    ForwardList<ComplexType> list(&mr);
    
    list.push_back(ComplexType(1, "First", 10.5));
    EXPECT_EQ(mr.allocated_count(), 1);
    
    list.pop_front();
    EXPECT_EQ(mr.free_count(), 1);
    
    list.push_back(ComplexType(2, "Second", 20.7));
    EXPECT_EQ(mr.allocated_count(), 1);
    EXPECT_EQ(mr.free_count(), 0);
}

TEST(IteratorTest, ForwardIteratorTag) {
    using iterator_category = typename ForwardList<int>::iterator::iterator_category;
    static_assert(std::is_same_v<iterator_category, std::forward_iterator_tag>);
    EXPECT_TRUE(true);
}

TEST(IteratorTest, STLAlgorithmCompatibility) {
    MapMemoryResource mr;
    ForwardList<int> list(&mr);
    
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    
    auto it = std::find(list.begin(), list.end(), 2);
    EXPECT_NE(it, list.end());
    EXPECT_EQ(*it, 2);
    
    EXPECT_EQ(std::count(list.begin(), list.end(), 2), 1);
}
