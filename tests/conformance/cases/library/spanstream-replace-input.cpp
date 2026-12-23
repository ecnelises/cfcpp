/* cf-test
purpose = "Rebind a readonly stream to a new literal."
clauses = ["ispanstream.members"]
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
  std::ispanstream s("hello");
  s.get();
  s.span("42");
  int n = 0;
  s >> n;
  return s.span().size() == 3 && s.get() == 0 ? n : 1;
}
