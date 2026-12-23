/* cf-test
purpose = "Accept a borrowed readonly view without a terminator."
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
  std::string_view view = "42";
  std::ispanstream s(view);
  int n = 0;
  s >> n;
  return s.eof() && !s.fail() ? n : 0;
}
