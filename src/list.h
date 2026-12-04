#ifndef LIST_H
#define LIST_H

#include <cstddef>

// Общий интерфейс списка с индексами от нуля.
template <typename T>
class List {
public:
    virtual ~List() = default;

    virtual void pushBack(T value) = 0;
    virtual void insert(std::size_t index, T value) = 0;
    virtual void removeAt(std::size_t index) = 0;
    virtual std::size_t size() const noexcept = 0;
};

#endif
