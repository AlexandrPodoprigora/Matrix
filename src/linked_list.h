#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <memory>
#include <stdexcept>
#include <utility>

#include "list.h"

// Двусвязный список. Каждый узел владеет следующим узлом.
template <typename T>
class LinkedList : public List<T> {
public:
    LinkedList() = default;
    ~LinkedList() override { clear(); }

    void pushBack(T value) override {
        insertBefore(nullptr, std::move(value));
    }

    void insert(std::size_t index, T value) override {
        if (index > size_) throw std::out_of_range("LinkedList::insert");
        Node* next = index == size_ ? nullptr : nodeAt(index);
        insertBefore(next, std::move(value));
    }

    void removeAt(std::size_t index) override {
        if (index >= size_) throw std::out_of_range("LinkedList::removeAt");
        removeNode(*nodeAt(index));
    }

    std::size_t size() const noexcept override { return size_; }

    // Доступ к первому и последнему элементам непустого списка.
    T& front() { return head_->value; }
    T& back() { return tail_->value; }

    template <typename Action>
    void forEach(Action action) {
        for (Node* node = head_.get(); node; node = node->next.get()) {
            action(node->value);
        }
    }

    template <typename Predicate>
    void removeIf(Predicate predicate) {
        Node* node = head_.get();
        while (node) {
            Node* next = node->next.get();
            if (predicate(node->value)) removeNode(*node);
            node = next;
        }
    }

    void clear() noexcept {
        while (head_) removeNode(*head_);
    }

private:
    struct Node {
        explicit Node(T&& item) : value(std::move_if_noexcept(item)) {}

        T value;
        Node* previous = nullptr;
        std::unique_ptr<Node> next;
    };

    std::unique_ptr<Node> head_;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

    Node* nodeAt(std::size_t index) {
        Node* node = head_.get();
        for (std::size_t position = 0; position < index; ++position) {
            node = node->next.get();
        }
        return node;
    }

    void insertBefore(Node* next, T&& value) {
        auto node = std::make_unique<Node>(std::move(value));
        Node* previous = next ? next->previous : tail_;
        auto& link = previous ? previous->next : head_;

        node->previous = previous;
        node->next = std::move(link);
        if (next) {
            next->previous = node.get();
        } else {
            tail_ = node.get();
        }
        link = std::move(node);
        ++size_;
    }

    void removeNode(Node& node) noexcept {
        Node* previous = node.previous;
        auto& link = previous ? previous->next : head_;
        auto removed = std::move(link);
        link = std::move(removed->next);

        if (link) {
            link->previous = previous;
        } else {
            tail_ = previous;
        }
        --size_;
    }
};

#endif
