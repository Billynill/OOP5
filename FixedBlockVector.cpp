//
// Created by Рустам on 13.11.2025.
//
#include "FixedBlockVector.hpp"
#include <iostream>

FixedBlockVectorResource::FixedBlockVectorResource(size_t size)
    : total_size(size), used_size(0) {

    if (size == 0) {
        throw std::invalid_argument("Размер memory resource не может быть 0");
    }

    try {
        memory_block = new std::byte[total_size];
        std::cout << "Memory resource создан с размером: " << total_size << " байт\n";
    } catch (const std::bad_alloc& e) {
        throw std::runtime_error("Не удалось выделить память для memory resource");
    }
}

FixedBlockVectorResource::~FixedBlockVectorResource() {
    delete[] memory_block;
    std::cout << "Memory resource уничтожен\n";
}

void* FixedBlockVectorResource::do_allocate(size_t bytes, size_t alignment) {
    if (bytes == 0) {
        throw std::invalid_argument("Нельзя выделить 0 байт");
    }

    size_t aligned_bytes = bytes;
    if (alignment > 1) {
        aligned_bytes = (bytes + alignment - 1) & ~(alignment - 1);
    }

    if (used_size + aligned_bytes > total_size) {
        throw std::bad_alloc();
    }

    void* ptr = memory_block + used_size;

    try {
        allocations.emplace_back(static_cast<std::byte*>(ptr), aligned_bytes);
    } catch (const std::bad_alloc& e) {
        throw std::bad_alloc();
    }

    used_size += aligned_bytes;

    std::cout << "Выделено " << aligned_bytes << " байт (выровнено из " << bytes
              << "), всего использовано: " << used_size << "/" << total_size << "\n";

    return ptr;
}

void FixedBlockVectorResource::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    if (!ptr) {
        return;
    }

    for (auto it = allocations.begin(); it != allocations.end(); ++it) {
        if (it->first == ptr) {
            allocations.erase(it);
            std::cout << "Освобождено " << bytes << " байт\n";
            break;
        }
    }

}

bool FixedBlockVectorResource::do_is_equal(const memory_resource& other) const noexcept {
    return this == &other;
}