/* cf-test
purpose = "Support member function templates in semantic class templates"
clauses = ["module.interface", "temp.mem", "temp.variadic", "temp.constr.decl"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_member_templates.cppm"]
*/
import semantic_member_templates;

template <class T>
constexpr bool can_add_wide =
    requires(Box<int> b, T x) { b.add_wide(x); };

static_assert(Box<int>{40}.add(2) == 42);
static_assert(Box<int>{40}.add(2.5) == 42.5);
static_assert(Box<double>{42.75}.as<int>() == 42);
static_assert(Box<int>{21}.scaled<2>() == 42);
static_assert(Box<int>{40}.add_wide(2) == 42);
static_assert(!can_add_wide<short>);
static_assert(Box<int>{10}.add_all(12, 20) == 42);
static_assert(Box<int>{42}.add_all() == 42);
static_assert(Box<int>{}.offset() == 42);
static_assert(Box<int>{}.offset(10, 12, 20) == 42);
static_assert(Box<int>::passthrough(42) == 42);

int main() {
  Box<int> b{10};
  return (b.add(32) == 42 && b.as<long>() == 10L && b.scaled<4>() == 40 &&
          b.add_wide(32) == 42 && b.add_all(10, 22) == 42 &&
          Box<int>::passthrough(42) == 42)
             ? 0
             : 1;
}
