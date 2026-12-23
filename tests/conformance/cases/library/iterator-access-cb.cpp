/* cf-test
purpose = "Array cbegin supplies a pointer to const elements"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
int main() {
  int a[2] = {40, 2};
  static_assert(std::is_same_v<decltype(std::cbegin(a)), const int *>);
  return *std::cbegin(a) + std::cend(a)[-1];
}
