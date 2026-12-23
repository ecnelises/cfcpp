/* cf-test
purpose = "Reset both sequences relative to the high mark."
clauses = ["stringbuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
int main() {
  std::stringbuf b("abcde");
  auto p = b.pubseekoff(-2, std::ios::end);
  b.sputc('!');
  return p == std::streampos(3) && b.sbumpc() == '!' && b.view() == "abc!e" ? 42
                                                                            : 1;
}
