/* cf-test
purpose = "Deduce a sized interval from a borrowed array"
clauses = ["range.subrange.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  r::subrange s(a);
  return s.front() + s.back();
}
