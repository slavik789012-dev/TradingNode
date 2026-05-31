cmake_minimum_required(VERSION 3.10)
project(HFT_Engine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) 

add_library(hft_core STATIC src/order_book.cpp src/order_pool.cpp)
target_include_directories(hft_core PUBLIC include)
add_executable(exchange_run src/main.cpp)
target_link_libraries(exchange_run PRIVATE hft_core)

if(MSVC)
    target_compile_options(exchange_run PRIVATE /O2 /W4 /WX)
    target_compile_options(hft_core PRIVATE /O2 /W4 /WX)
else()
    target_compile_options(exchange_run PRIVATE -O3 -Wall -Wextra -Werror)
    target_compile_options(hft_core PRIVATE -O3 -Wall -Wextra -Werror)
endif()