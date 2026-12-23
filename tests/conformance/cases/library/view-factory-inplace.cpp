/* cf-test
purpose = "Construct a nondefault element in place using multiple arguments"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct A {
  int n;
  constexpr A(int i, int j) : n(i + j) {}
};
int main() {
  r::single_view<A> s(std::in_place, 40, 2);
  return s.front().n;
}
