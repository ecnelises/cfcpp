/* cf-test
purpose = "Include the literal terminator in a borrowed input span."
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
  std::ispanstream s("42");
  int n = 0;
  s >> n;
  return s.get() == 0 && s.span().size() == 3 ? n : 1;
}
