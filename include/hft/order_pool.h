#pragma once
#include "order.h"
#include <cstdint>
#include <vector>

class OrderPool {
private:
	std::vector<Order> pool_;
	std::vector<size_t> free_indices_;
public:
	explicit OrderPool(size_t capacity);
	Order* allocate();
	void deallocate(size_t index);
	size_t available() const;
};