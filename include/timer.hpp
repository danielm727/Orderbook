#pragma once

#include <chrono>

using Timestamp = std::uint64_t;

inline Timestamp unix_time() 
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count();
}
