#include "MapMemoryResource.h"

void* MapMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    auto it = free_blocks_.lower_bound({alignment, bytes});
    
    if (it != free_blocks_.end() && it->first.first == alignment) {
        void* ptr = it->second;
        std::size_t block_size = it->first.second;
        
        free_blocks_.erase(it);
        allocated_blocks_[ptr] = {block_size, alignment};
        
        return ptr;
    }
    
    void* ptr = ::operator new(bytes, std::align_val_t(alignment));
    allocated_blocks_[ptr] = {bytes, alignment};
    
    return ptr;
}

void MapMemoryResource::do_deallocate(void* p, [[maybe_unused]] std::size_t bytes, [[maybe_unused]] std::size_t alignment) {
    auto it = allocated_blocks_.find(p);
    if (it != allocated_blocks_.end()) {
        BlockInfo info = it->second;
        free_blocks_.emplace(FreeKey{info.alignment, info.size}, p);
        allocated_blocks_.erase(it);
    }
}

bool MapMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

MapMemoryResource::~MapMemoryResource() {
    for (auto& [ptr, info] : allocated_blocks_) {
        ::operator delete(ptr, std::align_val_t(info.alignment));
    }
    
    for (auto& [key, ptr] : free_blocks_) {
        ::operator delete(ptr, std::align_val_t(key.first));
    }
    
    allocated_blocks_.clear();
    free_blocks_.clear();
}

std::size_t MapMemoryResource::allocated_count() const {
    return allocated_blocks_.size();
}

std::size_t MapMemoryResource::free_count() const {
    return free_blocks_.size();
}
