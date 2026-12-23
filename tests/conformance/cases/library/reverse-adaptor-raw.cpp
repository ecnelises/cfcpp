/* cf-test
purpose = "Use free reverse access functions with an array of known bound"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int v[] = {1, 2, 40};
  const int *p = v;
  auto i = std::rbegin(v);
  return std::rend(v) - i == 3 && std::crend(v).base() == p &&
                 std::crbegin(v) == i
             ? i[0] + i[1]
             : 0;
}
