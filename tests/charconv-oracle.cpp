// Feed one bounded input at a time, and expose only observable state.
// tests/charconv_exact.py supplies an independent exact-integer oracle.
#include "float_types.hpp"
#include <bit>
#include <charconv>
#include <cstdio>

template <class T> unsigned long long representation(T x) {
    if constexpr (sizeof(T) == 4)
        return std::bit_cast<unsigned>(x);
    else
        return std::bit_cast<unsigned long long>(x);
}

template <class T> void probe(char mode, const char* first, const char* last) {
    using F = std::chars_format;
    F format = mode == 'a'   ? F::hex
               : mode == 'f' ? F::fixed
               : mode == 'e' ? F::scientific
                             : F::general;
    T value = 42;
    auto result = std::from_chars(first, last, value, format);
    auto bits = representation(value);
    char status = result.ec == std::errc{}                      ? 'Y'
                  : result.ec == std::errc::invalid_argument    ? 'I'
                  : result.ec == std::errc::result_out_of_range ? 'R'
                                                                : 'X';
    if (status == 'Y') {
        char buffer[64];
        auto written = std::to_chars(buffer, buffer + sizeof(buffer), value);
        T copy = 0;
        auto read = std::from_chars(buffer, written.ptr, copy);
        if (written.ec != std::errc{} || read.ec != std::errc{} || read.ptr != written.ptr ||
            representation(copy) != bits)
            status = 'X';
    }
    std::printf("%c %d %llx\n", status, static_cast<int>(result.ptr - first), bits);
}

int main() {
    int width;
    char mode;
    char buffer[4096];
    while (std::scanf("%d %c %4095s", &width, &mode, buffer) == 3) {
        const char* end = buffer;
        while (*end)
            ++end;
        if (width == 32)
            probe<Binary32>(mode, buffer, end);
        else
            probe<Binary64>(mode, buffer, end);
    }
}
