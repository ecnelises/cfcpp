/* cf-test
purpose = "A C++26 tuple constructor propagates the nonthrowing properties of each element."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  static_assert(noexcept(std::tuple<long, int>(40, 2)));
  static_assert(noexcept(std::tuple<int, int>()));
  return 42;
}
