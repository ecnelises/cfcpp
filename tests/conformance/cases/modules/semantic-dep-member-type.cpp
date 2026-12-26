/* cf-test
purpose = "Semantic modules support dependent qualified member types (typename T::member, nested chains, template-id bases, and typename Self::member) across aliases, class templates, and function templates."
clauses = ["module.interface", "temp.res"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_dep_member_type.cppm"]
*/
#include <type_traits>
import semantic_dep_member_type;

static_assert(std::is_same_v<ValueOf<IntBox>, int>);
static_assert(std::is_same_v<DeepType<IntBox>, long>);
static_assert(std::is_same_v<TagOf<DerivedBox>, short>);
static_assert(std::is_same_v<WrapVal<int>, int>);
static_assert(std::is_same_v<Holder<IntBox>::elem_t, int>);
static_assert(Holder<IntBox>{10}.get() == 10);
static_assert(identity<DerivedBox>(12) == 12);
static_assert(SelfAlias<int>{20}.read() == 20);

int main() {
  Holder<IntBox> h{10};
  SelfAlias<int> s{20};
  ValueOf<DerivedBox> d = identity<DerivedBox>(12);
  return h.get() + s.read() + d;
}
