/* cf-test
purpose = "Read an integer from a mutable array preserving the delimiter."
clauses = ["ispanstream.cons"]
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
  char text[] = "42!";
  std::ispanstream s(text);
  int i = 0;
  s >> i;
  return s.span().size() == 4 && s.peek() == '!' ? i : 0;
}
