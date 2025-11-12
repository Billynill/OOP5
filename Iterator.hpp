//
// Created by Рустам on 13.11.2025.
//

#pragma once
#include <iterator>

template<typename T>
class QueueIterator {
private:
    typename T::Node* current;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = typename T::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = typename T::value_type*;
    using reference = typename T::value_type&;

    explicit QueueIterator(typename T::Node* node = nullptr) : current(node) {}

    reference operator*() const {
        if (!current) {
            throw std::runtime_error("Итератор невалиден");
        }
        return current->data;
    }

    pointer operator->() const {
        if (!current) {
            throw std::runtime_error("Итератор невалиден");
        }
        return &current->data;
    }

    QueueIterator& operator++() {
        if (current) {
            current = current->next;
        }
        return *this;
    }

    QueueIterator operator++(int) {
        QueueIterator temp = *this;
        ++(*this);
        return temp;
    }

    bool operator==(const QueueIterator& other) const {
        return current == other.current;
    }

    bool operator!=(const QueueIterator& other) const {
        return current != other.current;
    }
};