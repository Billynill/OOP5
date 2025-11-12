//
// Created by Рустам on 13.11.2025.
//

#pragma once
#include <memory_resource>
#include <vector>
#include <cstddef>

class FixedBlockVectorResource : public std::pmr::memory_resource {
private:
    std::byte* memory_block;
    size_t total_size;
    size_t used_size;
    std::vector<std::pair<std::byte*, size_t>> allocations;

public:
    explicit FixedBlockVectorResource(size_t size);
    ~FixedBlockVectorResource() override;

    FixedBlockVectorResource(const FixedBlockVectorResource&) = delete;
    FixedBlockVectorResource& operator=(const FixedBlockVectorResource&) = delete;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override;
    bool do_is_equal(const memory_resource& other) const noexcept override;
};