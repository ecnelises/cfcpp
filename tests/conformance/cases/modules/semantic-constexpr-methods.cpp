/* cf-test
purpose = "Preserve simple return-expression constexpr, consteval, and inline member functions (including const overloads, static methods, same-class member calls, and explicit specializations) across semantic modules."
clauses = ["dcl.constexpr", "class.mfct", "dcl.inline", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_constexpr_methods.cppm"]
*/
import semantic_constexpr_methods;

static_assert(Vec2(10, 30).sum() + Vec2::bias() == 42);
static_assert(Vec2(6, 12).weighted(5) == 42);
static_assert(Vec2::tag() == 10);
static_assert(Wrap<int>{21}.doubled() == 42);
constexpr Box cb{42};
static_assert(cb.value() == 42);
static_assert(Rect{3, 7}.twice_area() == 42);
static_assert(Rect{5, 8}.padded(1) == 42);
static_assert(Rect::double_bonus(10) == 40);

int main() {
  Vec2 v(10, 30);
  Box mb{41};
  const Box &rcb = mb;
  Rect r{5, 8};
  if (v.diff() != 20 || v.sum() != 40 || mb.value() != 42 || rcb.value() != 41 ||
      r.twice_area() != 80 || r.padded(1) != 42 || Rect::double_bonus(10) != 40)
    return 1;
  return Wrap<int>{21}.doubled();
}
