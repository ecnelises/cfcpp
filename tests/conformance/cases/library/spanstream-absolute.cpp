/* cf-test
purpose = "Position both sequences at the same absolute offset."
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
  char text[4]{};
  std::spanbuf b(text);
  auto p = b.pubseekpos(std::streampos(2));
  b.sputc('!');
  return p == std::streampos(2) && b.sgetc() == '!' && b.span().size() == 3 ? 42
                                                                            : 1;
}
