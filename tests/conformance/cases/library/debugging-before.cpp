/* cf-test
purpose = "Use a replacement defined before the debugging header."
clauses = ["debugging.syn", "debugging.utility", "dcl.fct.def.replace"]
mode = "run"
result = 42
years = [26]
*/
int calls;
namespace std {
bool is_debugger_present() noexcept { return ++calls == 2; }
} // namespace std
#include <debugging>
int main() {
  std::breakpoint_if_debugging();
  return std::is_debugger_present() ? 42 : 1;
}
