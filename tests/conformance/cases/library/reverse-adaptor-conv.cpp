/* cf-test
purpose = "Convert and assign reverse iterators across pointee qualifications"
clauses = ["reverse.iter.cons","reverse.iter.conv"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int a[] = {41, 1};
  std::reverse_iterator<int *> r(a + 2);
  std::reverse_iterator<const int *> s = r;
  ++r;
  auto v = *s;
  s = r;
  return v + *s;
}
