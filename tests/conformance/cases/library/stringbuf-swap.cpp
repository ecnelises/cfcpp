/* cf-test
purpose = "Exchange cursors over short and long storage."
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
  std::stringbuf b("abc"), c("01234567890123456789");
  b.sbumpc();
  c.sputc('x');
  swap(b, c);
  b.sputc('y');
  return c.sgetc() == 'b' && b.view() == "xy234567890123456789" &&
                 c.view() == "abc"
             ? 42
             : 1;
}
