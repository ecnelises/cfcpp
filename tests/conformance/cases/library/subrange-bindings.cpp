/* cf-test
purpose = "Bind the beginning and end of a pointer interval"
clauses = ["range.subrange.access","dcl.struct.bind"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  r::subrange<int *> s(a, a + 2);
  auto [b, e] = s;
  return *b + (e - b);
}
