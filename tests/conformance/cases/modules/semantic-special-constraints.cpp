/* cf-test
purpose = "Support noexcept(expr) and requires-clauses on semantic special members"
clauses = ["module.interface", "special", "temp.constr.decl", "class.dtor"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_special_constraints.cppm"]
*/
#include <type_traits>
import semantic_special_constraints;

constexpr Cell<int> a{5};
constexpr Cell<int> b{5};
constexpr Cell<int> c{6};
static_assert(a == b);
static_assert(a != c);
static_assert(noexcept(a == b));

static_assert(std::is_trivially_destructible_v<MultiDtor<char>>);
static_assert(std::is_trivially_destructible_v<MultiDtor<int>>);
static_assert(!std::is_destructible_v<MultiDtor<double>>);

static_assert(!std::is_copy_assignable_v<SubsumedAssign<char>>);
static_assert(!std::is_copy_assignable_v<SubsumedAssign<int>>);
static_assert(std::is_trivially_copy_assignable_v<SubsumedAssign<double>>);

int main() {
  Cell<int> x{1}, y{2};
  bool eq_noex = noexcept(x = y);
  x = y;
  Cell<double> d{3.0};
  MultiDtor<int> m{4};
  return (eq_noex && x == y && d.value == 3.0 && m.value == 4) ? 0 : 1;
}
