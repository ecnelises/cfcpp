/* cf-test
purpose = "Provide freestanding noexcept debugger utilities and an inactive default query."
clauses = ["debugging.syn", "debugging.utility", "dcl.fct.def.replace"]
mode = "run"
result = 42
years = [26]
*/
#include <debugging>
static_assert(__cpp_lib_debugging == 202403L);
static_assert(noexcept(std::is_debugger_present()));
static_assert(noexcept(std::breakpoint()));
static_assert(noexcept(std::breakpoint_if_debugging()));
int main() {
  std::breakpoint_if_debugging();
  return std::is_debugger_present() ? 1 : 42;
}
