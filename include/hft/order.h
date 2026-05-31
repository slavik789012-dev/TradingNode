#pragma once
#include <cstdint>

enum class Side : uint8_t {
    BUY,
    SELL
};

struct Order {
    uint64_t id;   
    uint64_t price;   
    uint32_t quantity; 
    Side side;        
};