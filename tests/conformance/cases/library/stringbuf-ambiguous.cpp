/* cf-test
purpose = "Reject current-relative seeks on both sequences at once."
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
  auto p = b.pubseekoff(0, std::ios::cur);
  b.sputc('x');
  return p == std::streampos(-1) && b.sgetc() == 'b' && b.view() == "xbc" ? 42
                                                                          : 0;
}
