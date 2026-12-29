/* cf-test
purpose = "Converting construction and assignment preserve both the position and the remaining count."
clauses = ["temp.friend", "counted.iter.const", "counted.iter.access"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int test() {
  int values[]{13, 29};
  std::counted_iterator<int *> a(values, 2);
  std::counted_iterator<const int *> b(a);
  int first = *b;
  ++a;
  b = a;
  return b.count() == 1 && b.base() == values + 1 ? first + *b : 0;
}
static_assert(test() == 42);
int main() { return test(); }
