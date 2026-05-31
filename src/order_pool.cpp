#include "hft/order_pool.h"

OrderPool::OrderPool(size_t capacity) {
    pool_.resize(capacity);

    free_indices_.reserve(capacity);

    for (size_t i = capacity; i > 0; --i) {
        free_indices_.push_back(i - 1);
    }
}

Order* OrderPool::allocate() {
    if (free_indices_.empty()) {
        return nullptr;
    }
    size_t index = free_indices_.back();
    free_indices_.pop_back();

    return &pool_[index];
}

void OrderPool::deallocate(size_t index) {
    free_indices_.push_back(index);
}

size_t OrderPool::available() const {
    return free_indices_.size();
}