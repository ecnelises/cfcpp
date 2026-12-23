/* cf-test
purpose = "Expose only the initialized prefix after formatting."
clauses = ["ospanstream.members"]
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
  char text[8]{};
  std::ospanstream s(text);
  s << 42;
  return s.span().size() == 2 && text[0] == '4' && text[1] == '2' ? 42 : 1;
}
