/* cf-test
purpose = "Constructibility and exception traits account for a direct class conversion."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
#include <type_traits>
struct Target {
  int x;
  Target(int n) : x(n) {}
};
struct Source {
  explicit operator Target() const noexcept { return Target{42}; }
};
static_assert(std::is_constructible_v<Target, Source>);
static_assert(!std::is_convertible_v<Source, Target>);
static_assert(std::is_nothrow_constructible_v<Target, Source>);
static_assert(!std::is_trivially_constructible_v<Target, Source>);
int main() { return 42; }
