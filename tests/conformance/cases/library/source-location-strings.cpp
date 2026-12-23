/* cf-test
purpose = "Preserve both observed strings across constexpr copies."
clauses = ["support.srcloc.class"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
#include <string_view>
int main() {
  constexpr auto a = L::current();
  constexpr L b(a);
  static_assert(std::string_view(a.file_name()) == b.file_name());
  return std::string_view(a.function_name()) == b.function_name() ? 42 : 1;
}
