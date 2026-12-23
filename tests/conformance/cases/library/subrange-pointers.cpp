/* cf-test
purpose = "Construct a pointer interval and read the derived interface"
clauses = ["range.subrange.ctor","view.interface.members"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  r::subrange<int *> s(a, a + 2);
  return s.front() + s.size();
}
