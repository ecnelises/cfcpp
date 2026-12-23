/* cf-test
purpose = "Reject an unsized policy with a sized sentinel"
clauses = ["range.subrange"]
mode = "diagnose"
code = "E.template"
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{1};
  r::subrange<int *, int *, r::subrange_kind::unsized> s(a, a + 1); // cf-fail
  return s.front();
}
