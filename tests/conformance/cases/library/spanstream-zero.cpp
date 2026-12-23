/* cf-test
purpose = "Permit positioning the empty default buffer at zero."
clauses = ["spanbuf.virtuals"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <spanstream>
#include <string_view>
#include <utility>
#include <limits>
#include <type_traits>
int main() {
  std::spanbuf b;
  auto p = b.pubseekoff(0, std::ios::beg);
  return b.span().empty() && p == std::streampos(0) ? 42 : 1;
}
