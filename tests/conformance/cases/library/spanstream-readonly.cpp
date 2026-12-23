/* cf-test
purpose = "Expose a const view and reject input-only buffer writes."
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
  char text[] = "12";
  std::ispanstream s(text);
  static_assert(std::is_same_v<decltype(s.span()), std::span<const char>>);
  return s.rdbuf()->sputc('X') == std::char_traits<char>::eof() &&
                 text[0] == '1'
             ? 42
             : 0;
}
