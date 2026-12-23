/* cf-test
purpose = "Check the supplied length against a sized sentinel"
clauses = ["range.subrange.ctor"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  r::subrange<int *> s(a, a + 2, 99u); // cf-fail
  return s.size();
}
