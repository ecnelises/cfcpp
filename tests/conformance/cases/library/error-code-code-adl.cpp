/* cf-test
purpose = "A specialized enum trait enables a code factory found by argument dependent lookup."
clauses = ["syserr.errcode.constructors","syserr.errcode.modifiers","basic.lookup.argdep"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
namespace sample {
enum class Kind { opening = 42 };
std::error_code make_error_code(Kind k) noexcept {
  return std::error_code(int(k), std::generic_category());
}
} // namespace sample
template <> struct std::is_error_code_enum<sample::Kind> : std::true_type {};
int main() {
  std::error_code e = sample::Kind::opening;
  std::error_code b;
  b = sample::Kind::opening;
  return e == b && e.category() == std::generic_category() ? b.value() : 1;
}
