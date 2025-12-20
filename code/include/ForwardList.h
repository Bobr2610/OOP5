#ifndef FORWARD_LIST_H
#define FORWARD_LIST_H

#include <memory_resource>
#include <iterator>
#include <cstddef>
#include <memory>
#include <utility>

template<typename T>
class ForwardList {
private:
    struct Node {
        T data;
        Node* next;
        
        template<typename... Args>
        Node(Args&&... args) : data(std::forward<Args>(args)...), next(nullptr) {}
    };
    
    Node* head_;
    Node* tail_;
    std::size_t size_;
    std::pmr::polymorphic_allocator<Node> allocator_;

public:
    class iterator {
    private:
        Node* node_;
        
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        iterator(Node* node = nullptr) : node_(node) {}
        
        iterator& operator++() {
            if (node_) {
                node_ = node_->next;
            }
            return *this;
        }
        
        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        
        reference operator*() const {
            return node_->data;
        }
        
        pointer operator->() const {
            return &node_->data;
        }
        
        bool operator==(const iterator& other) const {
            return node_ == other.node_;
        }
        
        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
        
        friend class ForwardList;
    };
    
    using const_iterator = iterator;
    
    explicit ForwardList(std::pmr::memory_resource* mr = nullptr)
        : head_(nullptr), tail_(nullptr), size_(0), allocator_(mr) {}
    
    ForwardList(const ForwardList& other)
        : head_(nullptr), tail_(nullptr), size_(0), allocator_(other.allocator_) {
        try {
            for (const auto& item : other) {
                push_back(item);
            }
        } catch (...) {
            clear();  // Clean up already copied nodes
            throw;
        }
    }
    
    ForwardList(ForwardList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_), 
          allocator_(std::move(other.allocator_)) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }
    
    ~ForwardList() {
        clear();
    }
    
    ForwardList& operator=(const ForwardList& other) {
        if (this != &other) {
            clear();
            allocator_ = other.allocator_;
            try {
                for (const auto& item : other) {
                    push_back(item);
                }
            } catch (...) {
                clear();  // Clean up partially copied nodes
                throw;
            }
        }
        return *this;
    }
    
    ForwardList& operator=(ForwardList&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            allocator_ = std::move(other.allocator_);
            other.head_ = nullptr;
            other.tail_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }
    
    void push_back(const T& value) {
        Node* new_node = allocator_.allocate(1);
        try {
            std::construct_at(new_node, value);
        } catch (...) {
            allocator_.deallocate(new_node, 1);
            throw;
        }
        
        if (tail_) {
            tail_->next = new_node;
            tail_ = new_node;
        } else {
            head_ = tail_ = new_node;
        }
        ++size_;
    }
    
    void push_back(T&& value) {
        Node* new_node = allocator_.allocate(1);
        try {
            std::construct_at(new_node, std::move(value));
        } catch (...) {
            allocator_.deallocate(new_node, 1);
            throw;
        }
        
        if (tail_) {
            tail_->next = new_node;
            tail_ = new_node;
        } else {
            head_ = tail_ = new_node;
        }
        ++size_;
    }
    
    void push_front(const T& value) {
        Node* new_node = allocator_.allocate(1);
        try {
            std::construct_at(new_node, value);
        } catch (...) {
            allocator_.deallocate(new_node, 1);
            throw;
        }
        
        new_node->next = head_;
        head_ = new_node;
        if (!tail_) {
            tail_ = new_node;
        }
        ++size_;
    }
    
    void push_front(T&& value) {
        Node* new_node = allocator_.allocate(1);
        try {
            std::construct_at(new_node, std::move(value));
        } catch (...) {
            allocator_.deallocate(new_node, 1);
            throw;
        }
        
        new_node->next = head_;
        head_ = new_node;
        if (!tail_) {
            tail_ = new_node;
        }
        ++size_;
    }
    
    void pop_front() {
        if (head_) {
            Node* to_delete = head_;
            head_ = head_->next;
            if (!head_) {
                tail_ = nullptr;
            }
            std::destroy_at(to_delete);
            allocator_.deallocate(to_delete, 1);
            --size_;
        }
    }
    
    void clear() {
        while (head_) {
            Node* to_delete = head_;
            head_ = head_->next;
            std::destroy_at(to_delete);
            allocator_.deallocate(to_delete, 1);
        }
        tail_ = nullptr;
        size_ = 0;
    }
    
    iterator begin() {
        return iterator(head_);
    }
    
    iterator end() {
        return iterator(nullptr);
    }
    
    const_iterator begin() const {
        return iterator(head_);
    }
    
    const_iterator end() const {
        return iterator(nullptr);
    }
    
    const_iterator cbegin() const {
        return begin();
    }
    
    const_iterator cend() const {
        return end();
    }
    
    std::size_t size() const {
        return size_;
    }
    
    bool empty() const {
        return size_ == 0;
    }
    
    T& front() {
        return head_->data;
    }
    
    const T& front() const {
        return head_->data;
    }
    
    T& back() {
        return tail_->data;
    }
    
    const T& back() const {
        return tail_->data;
    }
};

#endif

