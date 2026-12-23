/* cf-test
purpose = "Forward a deduced object before selecting a field"
clauses = ["dcl.fct","forward"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <type_traits>
#include <utility>
struct S {
  int x;
  auto &&get(this auto &&s) { return std::forward<decltype(s)>(s).x; }
};
static_assert(std::is_same_v<decltype(S{}.get()), int &&>);
int main() {
  S a{40};
  static_assert(std::is_same_v<decltype(a.get()), int &>);
  a.get() += 2;
  return a.x;
}
