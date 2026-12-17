#pragma once
#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string_view>

inline int number(std::string_view text) {
    int value;
    auto result = std::from_chars(text.data(), text.data() + text.size(), value);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size())
        throw std::invalid_argument("Invalid integer: " + std::string(text));
    return value;
}
