/* cf-test
purpose = "Support C++26 std::span construction from std::initializer_list for const element types with implicit dynamic extent and explicit fixed extent."
clauses = ["span.cons"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_span_initializer_list = 202311}
*/
#include <span>
#include <type_traits>
#include <version>

static_assert(__cpp_lib_span_initializer_list >= 202311L);
static_assert(
    std::is_convertible_v<std::initializer_list<int>, std::span<const int>>);
static_assert(!std::is_constructible_v<std::span<int>,
                                       std::initializer_list<int>>);
static_assert(!std::is_convertible_v<std::initializer_list<int>,
                                     std::span<const int, 3>>);
static_assert(std::is_constructible_v<std::span<const int, 3>,
                                      std::initializer_list<int>>);

constexpr int sum(std::span<const int> s) {
  int total = 0;
  for (int x : s)
    total += x;
  return total;
}

constexpr int sum3(std::span<const int, 3> s) {
  return s[0] + s[1] + s[2];
}

static_assert(sum({}) == 0);
static_assert(sum({10, 12, 20}) == 42);
static_assert(sum3(std::span<const int, 3>({10, 12, 20})) == 42);

int main() {
  if (sum({}) != 0)
    return 1;
  if (sum3(std::span<const int, 3>({10, 12, 20})) != 42)
    return 2;
  return sum({10, 12, 20});
}
