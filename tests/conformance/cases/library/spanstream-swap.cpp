/* cf-test
purpose = "Exchange stream states without changing the caller-owned arrays."
clauses = ["spanstream.swap"]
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
  std::spanstream x(a), y(b);
  x.get();
  y << '!';
  swap(x, y);
  return x.get() == '!' && y.get() == 'b' && x.span().data() == b &&
                 y.span().data() == a
             ? 42
             : 1;
}
