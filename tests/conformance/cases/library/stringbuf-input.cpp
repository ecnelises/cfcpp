/* cf-test
purpose = "Reject writes and differing putback in input-only mode."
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
  std::stringbuf b("abc", std::ios::in);
  return b.sputc('x') == std::char_traits<char>::eof() && b.sbumpc() == 'a' &&
                 b.sputbackc('x') == std::char_traits<char>::eof() &&
                 b.sgetc() == 'b'
             ? 42
             : 1;
}
