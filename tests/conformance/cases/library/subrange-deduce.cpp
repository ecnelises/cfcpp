/* cf-test
purpose = "Deduce the iterator and sentinel from two endpoints"
clauses = ["range.subrange","range.subrange.access"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  r::subrange s(a, a + 2);
  return s[0] + s[1];
}
