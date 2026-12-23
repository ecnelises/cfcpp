/* cf-test
purpose = "Rebind a writable stream to fresh storage and reset its cursor."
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
  char a[4]{}, b[2]{};
  std::ospanstream s(a);
  s << 1;
  s.span(b);
  s << 42;
  return a[0] == '1' && s.span().data() == b && b[0] == '4' &&
                 s.span().size() == 2
             ? 42
             : 1;
}
