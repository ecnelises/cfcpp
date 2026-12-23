/* cf-test
purpose = "A constexpr tuple formatter inherits the locking guarantees of its elements."
clauses = ["format.tuple", "format.formatter.locking"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
#include <tuple>
constexpr bool test() {
  std::tuple<int, char> v{42, 'x'};
  return std::format("{:m}", v) == "42: 'x'";
}
static_assert(test());
static_assert(
    std::enable_nonlocking_formatter_optimization<std::tuple<int, char>>);
int main() { return 42; }
