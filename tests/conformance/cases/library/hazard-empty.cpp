/* cf-test
purpose = "Keep an empty holder distinct from a registered holder with no association."
clauses = ["saferecl.hp.holder.general", "saferecl.hp.holder.ctor", "saferecl.hp.holder.mem", "saferecl.hp.holder.nonmem"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hazard_pointer>
#include <type_traits>
static_assert(!std::is_copy_constructible_v<std::hazard_pointer>);
static_assert(!std::is_copy_assignable_v<std::hazard_pointer>);
static_assert(std::is_nothrow_move_constructible_v<std::hazard_pointer>);
static_assert(std::is_nothrow_move_assignable_v<std::hazard_pointer>);
int main() {
  std::hazard_pointer a;
  auto b = std::make_hazard_pointer();
  if (!a.empty() || b.empty())
    return 1;
  b.reset_protection();
  std::swap(a, b);
  if (a.empty() || !b.empty())
    return 2;
  b = std::move(a);
  b = std::move(b);
  if (!a.empty() || b.empty())
    return 3;
  auto c = std::move(a);
  return c.empty() && a.empty() ? 42 : 4;
}
