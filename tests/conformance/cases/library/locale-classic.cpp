/* cf-test
purpose = "Classify, widen and narrow characters through the classic facet."
clauses = ["facet.ctype.char.members"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  auto &f = std::use_facet<std::ctype<char>>(std::locale::classic());
  return f.is(std::ctype_base::alpha, 'a') && f.toupper('q') == 'Q' &&
                 f.widen('#') == '#' && f.narrow('x', '?') == 'x'
             ? 42
             : 2;
}
