#include <algorithm>
#include <array>
#include <cerrno>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <functional>
#include <iterator>
#include <memory>
#include <new>
#include <numeric>
#include <optional>
#include <random>
#include <ranges>
#include <ratio>
#include <string>
#include <string_view>
#include <system_error>
#include <tuple>
#include <utility>
#include <variant>
#if __cplusplus >= 202302L
#include <expected>
#include <mdspan>
#endif
#if __cplusplus >= 202603L
static_assert(__cpp_lib_freestanding_algorithm >= 202502L);
static_assert(__cpp_lib_freestanding_array >= 202311L);
static_assert(__cpp_lib_freestanding_char_traits >= 202306L);
static_assert(__cpp_lib_freestanding_charconv >= 202306L);
static_assert(__cpp_lib_freestanding_cstdlib >= 202306L);
static_assert(__cpp_lib_freestanding_cstring >= 202311L);
static_assert(__cpp_lib_freestanding_cwchar >= 202306L);
static_assert(__cpp_lib_freestanding_errc >= 202306L);
static_assert(__cpp_lib_freestanding_expected >= 202311L);
static_assert(__cpp_lib_freestanding_functional >= 202306L);
static_assert(__cpp_lib_freestanding_iterator >= 202306L);
static_assert(__cpp_lib_freestanding_mdspan >= 202311L);
static_assert(__cpp_lib_freestanding_memory >= 202502L);
static_assert(__cpp_lib_freestanding_numeric >= 202502L);
static_assert(__cpp_lib_freestanding_operator_new >= 202306L);
static_assert(__cpp_lib_freestanding_optional >= 202506L);
static_assert(__cpp_lib_freestanding_random >= 202502L);
static_assert(__cpp_lib_freestanding_ranges >= 202306L);
static_assert(__cpp_lib_freestanding_ratio >= 202306L);
static_assert(__cpp_lib_freestanding_string_view >= 202311L);
static_assert(__cpp_lib_freestanding_tuple >= 202306L);
static_assert(__cpp_lib_freestanding_utility >= 202306L);
static_assert(__cpp_lib_freestanding_variant >= 202311L);
#include <version>
static_assert(__cpp_lib_freestanding_feature_test_macros >= 202306L);
#elif defined(__cpp_lib_freestanding_algorithm) ||                             \
    defined(__cpp_lib_freestanding_array)
#error premature freestanding feature macro
#endif
#if __STDC_HOSTED__
#error hosted mode
#endif
static_assert(std::ratio<6, 3>::num == 2);
static_assert(static_cast<int>(std::errc::invalid_argument) == EINVAL);
int main() {
  char buf[8]{};
  const char *source = "42";
  std::memcpy(buf, source, 3);
  if (std::string_view(buf) != "42" || std::char_traits<char>::length(buf) != 2)
    return 1;
  wchar_t wide[2]{};
  std::wmemcpy(wide, L"a", 2);
  if (std::wcslen(wide) != 1)
    return 2;
  int input = 0;
  auto r = std::from_chars(buf, buf + 2, input);
  if (r.ec != std::errc{} || std::abs(-input) != 42)
    return 3;
  std::array<int, 3> v{input - 2, 2, 0};
  std::ranges::sort(v);
  auto p = std::to_address(std::next(v.begin()));
  if (*p != 2)
    return 4;
  auto count = std::accumulate(v.begin(), v.end(), 0);
  auto saved = new (std::nothrow) int(count);
  if (!saved)
    return 6;
  std::variant<int, double> result(*saved);
  delete saved;
  auto value = std::get_if<int>(&result);
  std::minstd_rand rng(1);
  if (!value || !rng())
    return 5;
  std::optional<int> opt(*value);
  auto t = std::make_tuple(std::exchange(*opt, 0), *p);
  int total = std::apply(std::plus<>{}, t);
#if __cplusplus >= 202302L
  std::mdspan<int, std::extents<std::size_t, 3>> view(v.data());
  std::expected<int, int> ok(total - view[1]);
  return *ok;
#else
  return total - *p;
#endif
}
