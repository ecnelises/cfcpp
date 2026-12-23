/* cf-test
purpose = "Set badbit after a partial write to a full span."
clauses = ["spanbuf.virtuals","ostream.unformatted"]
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
  char text[3]{};
  std::ospanstream s(text);
  s << "abcd";
  return s.bad() && s.span().size() == 3 && text[2] == 'c' ? 42 : 1;
}
