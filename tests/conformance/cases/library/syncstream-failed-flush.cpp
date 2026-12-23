/* cf-test
purpose = "A failed destination flush causes flush_emit to set badbit."
clauses = ["ostream.manip","syncstream.syncbuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
struct Buffer : std::stringbuf {
  int sync() override { return -1; }
};
int main() {
  Buffer b;
  std::osyncstream s(&b);
  s << 42 << std::flush_emit;
  return s.bad() && b.str() == "42" ? 42 : 1;
}
