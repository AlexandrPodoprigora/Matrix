#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

#include <memory>
#include <stdexcept>
#include <utility>

#include "list.h"

// Динамический массив. Объекты создаются только в занятых ячейках.
template <typename T>
class ArrayList : public List<T> {
public:
    ArrayList() = default;
    ArrayList(const ArrayList&) = delete;
    ArrayList& operator=(const ArrayList&) = delete;

    ~ArrayList() override {
        clear();
        if (data_) Traits::deallocate(allocator_, data_, capacity_);
    }

    void pushBack(T value) override {
        growIfFull();
        append(std::move(value));
    }

    void insert(std::size_t index, T value) override {
        if (index > size_) throw std::out_of_range("ArrayList::insert");
        growIfFull();
        if (index == size_) {
            append(std::move(value));
            return;
        }

        Traits::construct(allocator_, data_ + size_, std::move_if_noexcept(data_[size_ - 1]));
        try {
            for (std::size_t position = size_ - 1; position > index; --position) {
                data_[position] = std::move(data_[position - 1]);
            }
            data_[index] = std::move(value);
        } catch (...) {
            Traits::destroy(allocator_, data_ + size_);
            throw;
        }
        ++size_;
    }

    void removeAt(std::size_t index) override {
        if (index >= size_) throw std::out_of_range("ArrayList::removeAt");
        for (std::size_t position = index; position + 1 < size_; ++position) {
            data_[position] = std::move(data_[position + 1]);
        }
        --size_;
        Traits::destroy(allocator_, data_ + size_);
    }

    std::size_t size() const noexcept override { return size_; }

    // Индекс должен быть меньше size().
    const T& operator[](std::size_t index) const noexcept { return data_[index]; }

    // Указатели на границы диапазона для стандартных алгоритмов.
    T* begin() noexcept { return data_; }
    T* end() noexcept { return size_ == 0 ? data_ : data_ + size_; }

    void clear() noexcept {
        destroyElements(data_, size_);
        size_ = 0;
    }

private:
    using Allocator = std::allocator<T>;
    using Traits = std::allocator_traits<Allocator>;

    Allocator allocator_;
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void append(T&& value) {
        Traits::construct(allocator_, data_ + size_, std::move_if_noexcept(value));
        ++size_;
    }

    void destroyElements(T* data, std::size_t count) noexcept {
        while (count > 0) {
            --count;
            Traits::destroy(allocator_, data + count);
        }
    }

    // Увеличивает буфер при заполнении и переносит в него элементы.
    void growIfFull() {
        if (size_ < capacity_) return;

        const std::size_t limit = Traits::max_size(allocator_);
        if (capacity_ == limit) throw std::length_error("ArrayList capacity");

        std::size_t newCapacity = 1;
        if (capacity_ > 0) {
            newCapacity = capacity_ > limit / 2 ? limit : capacity_ * 2;
        }

        T* newData = Traits::allocate(allocator_, newCapacity);
        std::size_t constructed = 0;
        try {
            for (; constructed < size_; ++constructed) {
                Traits::construct(allocator_, newData + constructed,
                                  std::move_if_noexcept(data_[constructed]));
            }
        } catch (...) {
            destroyElements(newData, constructed);
            Traits::deallocate(allocator_, newData, newCapacity);
            throw;
        }

        destroyElements(data_, size_);
        if (data_) Traits::deallocate(allocator_, data_, capacity_);
        data_ = newData;
        capacity_ = newCapacity;
    }
};

#endif
