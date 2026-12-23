/* cf-test
purpose = "Prefer native pointer-to-const traversal when available"
clauses = ["view.interface","range.access.cbegin"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct R : std::ranges::view_interface<R> {
  int *p;
  constexpr int *begin() { return p; }
  constexpr int *end() { return p + 1; }
  constexpr const int *begin() const { return p; }
  constexpr const int *end() const { return p + 1; }
};
int main() {
  int n = 42;
  R r{{}, &n};
  static_assert(std::is_same_v<decltype(r.cbegin()), const int *>);
  return *r.cbegin();
}
