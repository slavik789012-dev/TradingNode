#pragma once
#include "hft/order.h"
#include "hft/order_pool.h"
#include <map>
#include <list>

using OrderList = std::list<Order*>;

class OrderBook {
private:
    OrderPool* pool_;

    std::map<uint64_t, OrderList, std::greater<uint64_t>> bids_;

    std::map<uint64_t, OrderList> asks_;
    void match();

public:
    explicit OrderBook(OrderPool* pool);

    void add_order(uint64_t id, uint64_t price, uint32_t quantity, Side side);
};