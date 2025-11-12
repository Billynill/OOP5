//
// Created by Рустам on 13.11.2025.
//

#pragma once
#include <memory_resource>
#include <stdexcept>

template<typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;

        template<typename... Args>
        Node(Args&&... args) : data(std::forward<Args>(args)...), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t queue_size;

    using allocator_type = std::pmr::polymorphic_allocator<Node>;
    allocator_type alloc;

public:
    class Iterator {
    private:
        Node* current;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator(Node* node = nullptr) : current(node) {}

        reference operator*() const { return current->data; }
        pointer operator->() const { return &current->data; }

        Iterator& operator++() {
            current = current->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const Iterator& other) const { return current == other.current; }
        bool operator!=(const Iterator& other) const { return current != other.current; }
    };

    explicit Queue(std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        : head(nullptr), tail(nullptr), queue_size(0), alloc(mr) {}

    ~Queue() {
        while (!empty()) {
            pop();
        }
    }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void push(const T& value) {
        Node* new_node = alloc.allocate(1);
        try {
            alloc.construct(new_node, value);
        } catch (...) {
            alloc.deallocate(new_node, 1);
            throw;
        }

        if (tail) {
            tail->next = new_node;
        } else {
            head = new_node;
        }
        tail = new_node;
        ++queue_size;
    }

    void pop() {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }

        Node* old_head = head;
        head = head->next;

        alloc.destroy(old_head);
        alloc.deallocate(old_head, 1);
        --queue_size;

        if (empty()) {
            tail = nullptr;
        }
    }

    T& front() {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return head->data;
    }

    const T& front() const {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return head->data;
    }

    bool empty() const {
        return head == nullptr;
    }

    size_t size() const {
        return queue_size;
    }

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
};