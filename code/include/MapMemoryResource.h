#ifndef MAP_MEMORY_RESOURCE_H
#define MAP_MEMORY_RESOURCE_H

#include <memory_resource>
#include <map>
#include <cstddef>
#include <algorithm>

class MapMemoryResource : public std::pmr::memory_resource {
private:
    struct BlockInfo {
        std::size_t size;
        std::size_t alignment;
    };
    
    std::map<void*, BlockInfo> allocated_blocks_;
    std::map<void*, BlockInfo> free_blocks_;

    void* do_allocate(std::size_t bytes, std::size_t alignment) override {
        for (auto free_it = free_blocks_.begin(); free_it != free_blocks_.end(); ++free_it) {
            if (free_it->second.size >= bytes && free_it->second.alignment == alignment) {
                void* ptr = free_it->first;
                BlockInfo info = free_it->second;
                
                free_blocks_.erase(free_it);
                allocated_blocks_[ptr] = info;
                
                return ptr;
            }
        }
        
        void* ptr = ::operator new(bytes, std::align_val_t(alignment));
        allocated_blocks_[ptr] = {bytes, alignment};
        
        return ptr;
    }

    void do_deallocate(void* p, [[maybe_unused]] std::size_t bytes, [[maybe_unused]] std::size_t alignment) override {
        auto it = allocated_blocks_.find(p);
        if (it != allocated_blocks_.end()) {
            free_blocks_[p] = it->second;
            allocated_blocks_.erase(it);
        }
    }

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }

public:
    MapMemoryResource() = default;
    
    ~MapMemoryResource() override {
        for (auto& [ptr, info] : allocated_blocks_) {
            ::operator delete(ptr, std::align_val_t(info.alignment));
        }
        
        for (auto& [ptr, info] : free_blocks_) {
            ::operator delete(ptr, std::align_val_t(info.alignment));
        }
        
        allocated_blocks_.clear();
        free_blocks_.clear();
    }
    
    MapMemoryResource(const MapMemoryResource&) = delete;
    MapMemoryResource& operator=(const MapMemoryResource&) = delete;
    
    std::size_t allocated_count() const {
        return allocated_blocks_.size();
    }
    
    std::size_t free_count() const {
        return free_blocks_.size();
    }
};

#endif

