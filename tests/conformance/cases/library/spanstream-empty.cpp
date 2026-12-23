/* cf-test
purpose = "Fail an insertion into a zero-length span."
clauses = ["spanbuf.members"]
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
  std::span<char> empty;
  std::spanstream s(empty);
  s << 1;
  return s.bad() && s.span().empty() ? 42 : 1;
}
