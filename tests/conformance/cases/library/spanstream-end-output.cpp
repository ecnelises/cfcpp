/* cf-test
purpose = "Use the current put position as end for output-only spans."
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
  char b[12]{};
  std::ospanstream s(b);
  s << "abc";
  s.seekp(-1, std::ios::end);
  s << 'X';
  return s.good() && s.span().size() == 3 && b[2] == 'X' ? 42 : 1;
}
