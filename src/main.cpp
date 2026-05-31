#include "hft/order_pool.h"
#include "hft/order_book.h"
#include <iostream>

int main() {
    std::cout << "--- HFT Engine Simulation Start ---\n\n";

    OrderPool pool(1000);
    OrderBook book(&pool);

    std::cout << "1. Adding Bids (Buyers)...\n";
    book.add_order(1, 100, 50, Side::BUY);

    book.add_order(2, 99, 100, Side::BUY);

    std::cout << "2. Adding Ask (Aggressive Seller)...\n";
    book.add_order(3, 99, 60, Side::SELL);

    std::cout << "\n--- Simulation End ---\n";
    return 0;
}