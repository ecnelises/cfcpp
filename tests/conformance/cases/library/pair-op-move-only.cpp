/* cf-test
purpose = "A pair of move-only elements supports move assignment"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
struct M {
  int n;
  explicit M(int x) : n(x) {}
  M(M &&) = default;
  M(const M &) = delete;
  M &operator=(M &&) = default;
};
int main() {
  auto p = std::make_pair(M(1), 1);
  p = std::make_pair(M(40), 2);
  return p.first.n + p.second;
}
