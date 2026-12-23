/* cf-test
purpose = "Preserve both cursors when move-assigning a long sequence."
clauses = ["stringbuf.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
int main() {
  std::stringbuf b("01234567890123456789");
  b.sbumpc();
  b.sputn("xy", 2);
  std::stringbuf c;
  c = std::move(b);
  c.sputc('!');
  return c.sgetc() == 'y' && c.view() == "xy!34567890123456789" &&
                 b.view().empty()
             ? 42
             : 1;
}
