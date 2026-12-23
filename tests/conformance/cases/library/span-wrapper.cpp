/* cf-test
purpose = "A constant wrapper count deduces its extent in the iterator and size guide."
clauses = ["span.deduct"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <span>
#include <utility>
int main() {
  int a[]{40, 2};
  std::span s(a, std::cw<2>);
  static_assert(decltype(s)::extent == 2);
  return s.front() + s.size();
}
