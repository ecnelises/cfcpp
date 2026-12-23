/* cf-test
purpose = "An integral constant count enables static extent deduction."
clauses = ["span.deduct"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <span>
int main() {
  int a[]{40, 2};
  std::span s(a, std::integral_constant<int, 2>{});
  static_assert(decltype(s)::extent == 2);
  return s.front() + s.size();
}
