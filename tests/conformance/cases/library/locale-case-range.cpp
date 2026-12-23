/* cf-test
purpose = "Apply locale-aware upper and lower case conversions to a range."
clauses = ["facet.ctype.char.members"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  auto &f = std::use_facet<std::ctype<char>>(std::locale::classic());
  char s[] = "Test 123";
  if (f.toupper(s, s + 8) != s + 8 || std::string(s) != "TEST 123")
    return 3;
  return f.tolower(s, s + 8) == s + 8 && std::string(s) == "test 123" ? 42 : 4;
}
