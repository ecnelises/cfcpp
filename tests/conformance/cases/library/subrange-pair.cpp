/* cf-test
purpose = "Convert endpoints to a compatible pair"
clauses = ["range.subrange.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  r::subrange<int *> s(a, a + 2);
  std::pair<int *, int *> p = s;
  return *p.first + (p.second - p.first);
}
