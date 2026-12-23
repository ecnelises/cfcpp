/* cf-test
purpose = "Access the first and final element of a built-in array"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
int main() {
  int a[3]{21, 19, 2};
  auto p = std::begin(a);
  return *p + p[1] + std::end(a)[-1];
}
