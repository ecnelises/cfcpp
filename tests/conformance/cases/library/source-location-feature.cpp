/* cf-test
purpose = "Expose the library feature and nonthrowing observers."
clauses = ["source.location.syn","support.srcloc.obs"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
static_assert(__cpp_lib_source_location == 201907L);
int main() {
  static_assert(noexcept(L::current()));
  constexpr auto l = L::current();
  static_assert(noexcept(l.file_name()) && noexcept(l.line()) &&
                noexcept(l.column()) && noexcept(l.function_name()));
  return 42;
}
