/* cf-test
purpose = "Resolve a weak debugger query to the replacement in a separate translation unit."
clauses = ["debugging.syn", "debugging.utility", "dcl.fct.def.replace"]
mode = "run"
result = 42
years = [26]
units = ["units/debug-units.cc"]
*/
#include <debugging>
extern int calls;
int main() {
  std::breakpoint_if_debugging();
  return std::is_debugger_present() && calls == 2 ? 42 : 1;
}
