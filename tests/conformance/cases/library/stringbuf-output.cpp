/* cf-test
purpose = "Overwrite an existing prefix without enabling input."
clauses = ["stringbuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
int main() {
  std::stringbuf b("ab", std::ios::out);
  b.sputc('x');
  return b.sgetc() == std::char_traits<char>::eof() && b.view() == "xb" ? 42
                                                                        : 1;
}
