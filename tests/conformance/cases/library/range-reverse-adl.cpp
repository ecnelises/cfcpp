/* cf-test
purpose = "Use ADL to obtain both reverse endpoints of a custom sequence"
clauses = ["range.access.rbegin","range.access.rend"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct X {
  int a[2];
  friend auto rbegin(X &s) { return std::make_reverse_iterator(s.a + 2); }
  friend auto rend(X &s) { return std::make_reverse_iterator(s.a); }
};
int main() {
  X x{{0, 42}};
  return std::ranges::rend(x) - std::ranges::rbegin(x) == 2
             ? *std::ranges::rbegin(x)
             : 0;
}
