/* cf-test
purpose = "Flush immediately on request even with automatic emission disabled."
clauses = ["ostream.manip"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::ostringstream b;
  std::osyncstream s(b);
  s << 42 << std::flush_emit;
  return b.str() == "42" ? 42 : 2;
}
