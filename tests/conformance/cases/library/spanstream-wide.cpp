/* cf-test
purpose = "Format and read back an integer through wide span storage."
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
  wchar_t x[4]{};
  std::wspanstream s(x);
  s << 42 << L' ';
  int n = 0;
  s >> n;
  return s.span().size() == 3 && x[2] == L' ' ? n : 1;
}
