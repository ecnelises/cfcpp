/* cf-test
purpose = "Consult the replacement for every conditional breakpoint."
clauses = ["debugging.syn", "debugging.utility", "dcl.fct.def.replace"]
mode = "run"
result = 42
years = [26]
*/
#include <debugging>
int calls;
namespace std {
bool is_debugger_present() noexcept {
  ++calls;
  return false;
}
} // namespace std
int main() {
  std::breakpoint_if_debugging();
  std::breakpoint_if_debugging();
  return calls == 2 ? 42 : 1;
}
