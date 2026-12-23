/* cf-test
purpose = "Compare and assign iterators with convertible base types and a common endpoint"
clauses = ["counted.iter.const","counted.iter.cmp"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int f() {
  int a[] = {1, 41};
  std::counted_iterator it(a, 2);
  std::counted_iterator<const int *> first = it;
  auto end = it + 2;
  --end;
  it += 1;
  first = it;
  it -= 1;
  return (first <=> it) > 0 && end == first && it < end ? *it + *end : 0;
}
static_assert(f() == 42);
int main() { return f(); }
