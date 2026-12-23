/* cf-test
purpose = "Emission manipulators preserve ordinary nonsynchronized stream output."
clauses = ["ostream.manip"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::ostringstream s;
  s << std::emit_on_flush << 42 << std::noemit_on_flush << std::flush_emit;
  return s.good() && s.str() == "42" ? 42 : 1;
}
