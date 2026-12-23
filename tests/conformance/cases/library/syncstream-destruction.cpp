/* cf-test
purpose = "Transfer pending output from a named synchronized stream on destruction."
clauses = ["syncstream.syncbuf.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::ostringstream b;
  {
    std::osyncstream s(b);
    s << 42;
    if (!b.str().empty())
      return 1;
  }
  return b.str() == "42" ? 42 : 2;
}
