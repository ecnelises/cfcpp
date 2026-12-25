/* cf-test
purpose = "Preserve access specifiers, alignas, bit-fields, and [[no_unique_address]] on class template members across semantic module interfaces."
clauses = ["temp.class", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_members.cppm"]
*/
#include <type_traits>
import semantic_template_members;

static_assert(alignof(AlignedBox<int, 16>) == 16);
static_assert(!std::is_aggregate_v<AccessBox<int>>);

constexpr int check_const() {
  BitPack<unsigned, 5> bp{10u, 2u};
  AlignedBox<int, 16> ab{20};
  Compressed<EmptyTag, int> cp{{}, 10};
  return int(bp.lo + bp.hi) + ab.val + cp.value;
}
static_assert(check_const() == 42);

int main() {
  BitPack<unsigned, 5> bp{10u, 2u};
  AlignedBox<int, 16> ab{20};
  Compressed<EmptyTag, int> cp{{}, 10};
  return int(bp.lo + bp.hi) + ab.val + cp.value;
}
