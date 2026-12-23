/* cf-test
purpose = "Begin an ate output sequence at the end of the storage."
clauses = ["spanbuf.members"]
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
  char x[6]{};
  std::ospanstream s(x, std::ios::ate);
  return s.span().size() == 6 && s.tellp() == std::streampos(6) ? 42 : 1;
}
