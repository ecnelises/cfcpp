/* cf-test
purpose = "Replace the span through the virtual setbuf operation."
clauses = ["spanbuf.virtuals"]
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
  char a[2]{}, b[4]{};
  std::spanbuf s(a);
  s.sputc('x');
  auto *p = s.pubsetbuf(b, 4);
  s.sputn("test", 4);
  return p == &s && a[0] == 'x' && s.span().size() == 4 && s.sgetc() == 't' &&
                 b[3] == 't'
             ? 42
             : 1;
}
