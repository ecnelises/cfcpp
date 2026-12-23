/* cf-test
purpose = "A counted contiguous iterator and default sentinel supply the data and distance."
clauses = ["span.cons","span.deduct"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
#include <span>
int main() {
  int a[]{0, 40, 2};
  std::counted_iterator i(a + 1, 2);
  std::span s(i, std::default_sentinel);
  return s.front() + s.back();
}
