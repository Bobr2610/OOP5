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
    
    using FreeKey = std::pair<std::size_t, std::size_t>;
    
    std::map<void*, BlockInfo> allocated_blocks_;
    std::multimap<FreeKey, void*> free_blocks_;

    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

public:
    MapMemoryResource() = default;
    ~MapMemoryResource() override;
    
    MapMemoryResource(const MapMemoryResource&) = delete;
    MapMemoryResource& operator=(const MapMemoryResource&) = delete;
    
    std::size_t allocated_count() const;
    std::size_t free_count() const;
};

#endif
