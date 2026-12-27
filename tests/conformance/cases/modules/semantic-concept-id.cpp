/* cf-test
purpose = "Semantic modules support concept-id expressions across concept composition, requires-clauses, static_assert, variable templates, and if constexpr."
clauses = ["module.interface", "temp.constr.decl", "expr.prim.id.unqual", "temp.constr.order", "temp.over.link", "temp.arg.template"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_concept_id.cppm"]
*/
import semantic_concept_id;

static_assert(Wide<int>);
static_assert(!Wide<char>);
static_assert(VeryWide<long long>);
static_assert(!VeryWide<int>);
static_assert(SizeAtLeast<int, 4>);
static_assert(!SizeAtLeast<short, 4>);
static_assert(is_wide_v<int>);
static_assert(!is_wide_v<char>);
static_assert(head_width(0) == 1 && tail_width(0) == 2);
static_assert(head_width(0LL) == 20 && tail_width(0LL) == 22);

constexpr WideBox<int> wb{42};
static_assert(wb.get() == 42);
static_assert(AcceptWide<WideBox>{42}.get() == 42);
static_assert(AcceptVeryWide<WideBox>{42}.get() == 42);
static_assert(AcceptVeryWide<VeryWideBox>{42}.value == 42);
static_assert(pick_width(0LL) + pick_width(0) + pick_width(char{0}) == 42);

int main() {
  if (head_width(0LL) + tail_width(0LL) != 42)
    return 2;
  WideBox<int> rwb{42};
  int w = pick_width(0LL) + pick_width(0) + pick_width(char{0});
  return w == 42 && is_wide_v<int> && !is_wide_v<char> ? rwb.get() : 1;
}
