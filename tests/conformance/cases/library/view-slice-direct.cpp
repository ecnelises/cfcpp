/* cf-test
purpose = "Direct initialization accepts a conversion and a count"
clauses = ["range.take.view","dcl.ambig.res"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{40, 2, 3};
  using R = std::ranges::ref_view<int[3]>;
  std::ranges::take_view<R> v(R(a), 2);
  return v.front() + v.size();
}
