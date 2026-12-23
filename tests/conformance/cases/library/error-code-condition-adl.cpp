/* cf-test
purpose = "A specialized enum trait enables condition construction and assignment via ADL."
clauses = ["syserr.errcondition.constructors","syserr.errcondition.modifiers","basic.lookup.argdep"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
namespace sample {
enum class Kind { opening = 42 };
std::error_condition make_error_condition(Kind k) noexcept {
  return std::error_condition(int(k), std::system_category());
}
} // namespace sample
template <>
struct std::is_error_condition_enum<sample::Kind> : std::true_type {};
int main() {
  std::error_condition c = sample::Kind::opening;
  std::error_condition d;
  d = sample::Kind::opening;
  return c == d && c.category() == std::system_category() ? d.value() : 1;
}
