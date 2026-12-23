/* cf-test
purpose = "Keep independent storage after moving a short sequence."
clauses = ["stringbuf.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
int main() {
  std::stringbuf b("abc");
  b.sbumpc();
  b.sputn("xy", 2);
  std::stringbuf c(std::move(b));
  c.sputc('!');
  b.sputc('q');
  return c.sgetc() == 'y' && c.view() == "xy!" && b.view() == "q" ? 42 : 1;
}
