/* cf-test
purpose = "Round-trip deleted free functions, deleted special members, and C++26 deletion messages through semantic module interfaces."
clauses = ["module.interface", "dcl.fct.def.delete"]
mode = "run"
result = 42
units = ["units/semantic_deleted.cppm"]
*/
#include <type_traits>
import semantic_deleted;

static_assert(!std::is_copy_constructible_v<MoveOnly>);
static_assert(!std::is_copy_assignable_v<MoveOnly>);
static_assert(std::is_move_constructible_v<MoveOnly>);

int main() {
  MoveOnly a(20);
  MoveOnly b(static_cast<MoveOnly &&>(a));
  return accept(22) + b.v;
}
