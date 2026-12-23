/* cf-test
purpose = "Convert a mutable interval to an interval of const elements"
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
  r::subrange<const int *> c = s;
  return c.front() + c.size();
}
