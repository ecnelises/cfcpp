/* cf-test
purpose = "Expose a copyable leap second and comparisons in both operand orders."
clauses = ["time.zone.leap.overview", "time.zone.leap.members", "time.zone.leap.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

using L = leap_second;
static_assert(std::is_copy_constructible_v<L> && std::is_copy_assignable_v<L>);
static_assert(!std::is_default_constructible_v<L>);
static_assert(requires(const L &a, const L &b, sys_time<milliseconds> t) {
  { a.date() } noexcept -> std::same_as<sys_seconds>;
  { a.value() } noexcept -> std::same_as<seconds>;
  { a <=> b } noexcept -> std::same_as<std::strong_ordering>;
  { a <=> t } noexcept -> std::same_as<std::strong_ordering>;
  a == t;
  t == a;
  a != t;
  t != a;
  t < a;
  a < t;
  t > a;
  a > t;
  t <= a;
  a <= t;
  t >= a;
  a >= t;
});
int main() { return 42; }
