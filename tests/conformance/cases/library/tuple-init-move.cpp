/* cf-test
purpose = "Construct, move and replace a tuple with a move-only element."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
struct M {
  int n;
  M(int x) : n(x) {}
  M(M &&) = default;
  M(const M &) = delete;
  M &operator=(M &&) = default;
};
int main() {
  auto t = std::make_tuple(1, M(40));
  auto p = std::move(t);
  p = std::make_tuple(2, M(40));
  return std::get<0>(p) + std::get<1>(p).n;
}
