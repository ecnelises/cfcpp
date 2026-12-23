/* cf-test
purpose = "Reject deduction of a signed counter paired with an unsigned bound"
clauses = ["range.iota.view"]
mode = "diagnose"
code = "E.template.deduction"
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  r::iota_view s(1, 43u); // cf-fail
  return s.size();
}
