/* cf-test
purpose = "Toggle emission behavior through allocator-independent output manipulators."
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
  s << std::emit_on_flush << '4' << std::flush;
  if (b.str() != "4")
    return 1;
  s << std::noemit_on_flush << '2' << std::flush;
  if (b.str() != "4")
    return 2;
  s << std::flush_emit;
  return b.str() == "42" ? 42 : 3;
}
