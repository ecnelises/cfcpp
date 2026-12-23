/* cf-test
purpose = "Widen and narrow a sequence while checking both return positions."
clauses = ["locale.ctype.members"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  auto &f = std::use_facet<std::ctype<wchar_t>>(std::locale::classic());
  char s[] = "Test 123";
  wchar_t b[8]{};
  char result[9]{};
  if (f.widen(s, s + 8, b) != s + 8 || f.narrow(b, b + 8, '?', result) != b + 8)
    return 0;
  return std::string(result) == "Test 123" ? 42 : 4;
}
