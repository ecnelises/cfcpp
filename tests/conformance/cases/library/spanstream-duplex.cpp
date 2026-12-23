/* cf-test
purpose = "Read back formatted output through an independent input cursor."
clauses = ["spanstream.cons"]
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
  std::spanstream s(text);
  s << 42 << '!';
  int n = 0;
  s >> n;
  return s.span().size() == 3 && s.get() == '!' ? n : 0;
}
