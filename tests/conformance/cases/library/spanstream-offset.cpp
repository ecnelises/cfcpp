/* cf-test
purpose = "Reject a positive offset that would overflow when added to end."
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
  char b[] = "xy";
  std::spanbuf s(b);
  auto p = s.pubseekoff(std::numeric_limits<std::streamoff>::max(),
                        std::ios::end, std::ios::in);
  return p == std::streampos(-1) && s.sgetc() == 'x' ? 42 : 1;
}
