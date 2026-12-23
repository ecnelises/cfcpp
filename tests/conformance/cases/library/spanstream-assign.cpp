/* cf-test
purpose = "Replace the input buffer and current position by move assignment."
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
  char a[] = "abc", b[] = "XYZ";
  std::ispanstream x(a), y(b);
  x.get();
  y = std::move(x);
  return y.get() == 'b' && y.span().data() == a ? 42 : 1;
}
