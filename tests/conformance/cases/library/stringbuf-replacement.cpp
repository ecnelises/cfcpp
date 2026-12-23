/* cf-test
purpose = "Permit a differing putback when writing is enabled."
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
  std::stringbuf b("abc");
  b.sbumpc();
  auto c = b.sputbackc('x');
  return c == 'x' && b.view() == "xbc" && b.sgetc() == 'x' ? 42 : 1;
}
