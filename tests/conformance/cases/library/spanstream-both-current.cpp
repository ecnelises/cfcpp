/* cf-test
purpose = "Reject a combined current-relative seek without moving either cursor."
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
  char b[] = "xyz";
  std::spanbuf s(b);
  s.sbumpc();
  auto p = s.pubseekoff(1, std::ios::cur);
  return p == std::streampos(-1) && s.sgetc() == 'y' && s.span().empty() ? 42
                                                                         : 0;
}
