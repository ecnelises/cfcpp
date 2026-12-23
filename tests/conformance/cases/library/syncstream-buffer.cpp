/* cf-test
purpose = "Transfer a buffered character only on the first successful emit."
clauses = ["syncstream.syncbuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::stringbuf b;
  std::syncbuf s(&b);
  s.sputc('*');
  if (!b.str().empty() || !s.emit())
    return 1;
  return b.str()[0];
}
