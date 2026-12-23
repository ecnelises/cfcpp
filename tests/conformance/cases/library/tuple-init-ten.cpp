/* cf-test
purpose = "Index a tuple created from ten values."
clauses = ["tuple.creation","tuple.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  auto t = std::make_tuple(1, 2, 3, 4, 5, 6, 7, 8, 9, 42);
  return std::get<9>(t);
}
