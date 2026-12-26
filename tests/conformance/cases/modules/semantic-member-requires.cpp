/* cf-test
purpose = "Support trailing requires-clauses on semantic class template members"
clauses = ["module.interface", "temp.constr.decl"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_member_requires.cppm"]
*/
#include <type_traits>
import semantic_member_requires;

template <class T>
constexpr bool has_only_wide = requires(Tagged<T> x) { x.only_wide(); };

static_assert(!has_only_wide<char>);
static_assert(has_only_wide<int>);
static_assert(!std::is_convertible_v<Tagged<char>, int>);
static_assert(std::is_convertible_v<Tagged<int>, int>);

constexpr Tagged<char> tc{char(5)};
constexpr Tagged<int> ti{7};
constexpr Tagged<double> td{9.0};

static_assert(tc.bucket() == 1);
static_assert(ti.bucket() == 2);
static_assert(td.bucket() == 3);
static_assert(ti.only_wide() == 7);
static_assert(int(ti) == 17);
static_assert(int(td) == 19);

int main() {
  Tagged<char> c{char(5)};
  Tagged<int> i{7};
  Tagged<double> d{9.0};
  int ok = c.bucket() == 1 && i.bucket() == 2 && d.bucket() == 3 &&
           i.only_wide() == 7 && int(i) == 17 && int(d) == 19;
  return ok ? 0 : 1;
}
