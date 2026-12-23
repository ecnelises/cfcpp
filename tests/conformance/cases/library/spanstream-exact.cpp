/* cf-test
purpose = "Fill a fixed output buffer exactly without an error."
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
  char text[2]{};
  std::ospanstream s(text);
  s << 42;
  return s.good() && s.span().size() == 2 && text[1] == '2' ? 42 : 1;
}
