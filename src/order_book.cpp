#include "hft/order_book.h"
#include <iostream>
#include <algorithm>

OrderBook::OrderBook(OrderPool* pool) : pool_(pool) {}

void OrderBook::add_order(uint64_t id, uint64_t price, uint32_t quantity, Side side)
{
    Order* new_order = pool_->allocate();
    if (new_order == nullptr) {
        return;
    }

    new_order->id = id;
    new_order->price = price;
    new_order->quantity = quantity;
    new_order->side = side;

    if (side == Side::BUY) {
        bids_[price].push_back(new_order);
    }
    else {
        asks_[price].push_back(new_order);
    }

    match();
}

void OrderBook::match()
{
    while (!bids_.empty() && !asks_.empty()) {
        auto best_bid = bids_.begin();
        auto best_ask = asks_.begin();

        if (best_bid->first < best_ask->first) {
            break;
        }

        auto& bid_queue = best_bid->second;
        auto& ask_queue = best_ask->second;

        Order* bid_order = bid_queue.front();
        Order* ask_order = ask_queue.front();

        uint32_t match_qty = std::min(bid_order->quantity, ask_order->quantity);

        std::cout << "[TRADE EXECUTED] " << match_qty << " shares | Buyer ID: " << bid_order->id << " <-> Seller ID: " << ask_order->id << "\n";

        bid_order->quantity -= match_qty;
        ask_order->quantity -= match_qty;

        if (bid_order->quantity == 0) {
            bid_queue.pop_front();
        }
        if (ask_order->quantity == 0) {
            ask_queue.pop_front();
        }

        if (bid_queue.empty()) {
            bids_.erase(best_bid);
        }
        if (ask_queue.empty()) {
            asks_.erase(best_ask);
        }
    }
}