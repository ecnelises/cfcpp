#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <expected>
#include <filesystem>
#include <ranges>
#include <stdexcept>
#include <string>

int main(int argc, char **) {
  static_assert(sizeof(size_t) == 8 && sizeof(void *) == 8);
  static_assert(std::endian::native == std::endian::little);
  std::expected<int, int> value = argc;
  auto result =
      value.and_then([](int n) -> std::expected<int, int> { return n + 20; })
          .transform([](int n) { return n * 2; });
  std::array data{3, 1, 2};
  std::ranges::sort(data);
  char bytes[32];
  auto last = std::to_chars(bytes, bytes + sizeof(bytes), UINT64_MAX);
  uint64_t n = 0;
  auto parsed = std::from_chars(bytes, last.ptr, n);
  __uint128_t wide = __uint128_t(n) * n;
  if (*result != 42 || data.front() != 1 || parsed.ec != std::errc{} ||
      uint64_t(wide >> 64) != UINT64_MAX - 1 ||
      std::filesystem::path("a/../b/c").lexically_normal() != "b/c")
    return 1;
  try {
    throw std::runtime_error("caught");
  } catch (const std::runtime_error &e) {
    std::printf("libc++ %d, %zu-bit host, exceptions %s\n", _LIBCPP_VERSION,
                8 * sizeof(void *), e.what());
    return 0;
  }
  return 2;
}
