// Differential probe. The same source is compiled by cfcpp and a reference
// compiler. The Python driver provides finite IEEE-754 bit patterns.
#include "float_types.hpp"
#include <bit>
#include <cstdio>
#include <format>
#include <string>

template <class T> void print_sample(T v) {
    std::puts(std::format("{}|{:#}|{:g}|{:#.3g}|{:a}|{:.1a}|{:.0f}|{:.9e}|{:.17G}|{:+025.5f}", v, v,
                          v, v, v, v, v, v, v, v)
                  .c_str());
}
int main() {
    unsigned long long bits;
    unsigned width;
    while (std::scanf("%u %llx", &width, &bits) == 2) {
        if (width == 32)
            print_sample(std::bit_cast<Binary32>(static_cast<unsigned>(bits)));
        else
            print_sample(std::bit_cast<Binary64>(bits));
    }
}
