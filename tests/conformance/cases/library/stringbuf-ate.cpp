/* cf-test
purpose = "Begin at the end of the initialized output sequence."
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
  std::stringbuf b("abc", std::ios::in | std::ios::out | std::ios::ate);
  b.sputc('d');
  return b.sgetc() == 'a' && b.str() == "abcd" ? 42 : 1;
}
