/* cf-test
purpose = "Convert a three-element array into a tuple then decompose the result."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
#include <array>
int main() {
  auto r = std::array<int, 3>{12, 14, 16};
  std::tuple<int, int, int> t = r;
  auto [a, b, c] = t;
  return a + b + c;
}
