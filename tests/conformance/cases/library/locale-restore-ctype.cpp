/* cf-test
purpose = "The classic character facet remains usable in a combined locale."
clauses = ["locale.members","facet.ctype.special"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  auto l =
      std::locale::classic().combine<std::ctype<char>>(std::locale::classic());
  return std::isspace(' ', l) ? 42 : 0;
}
