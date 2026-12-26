/* cf-test
purpose = "Preserve postfix member access (., ->) and subscript ([]) expressions in DependentValue and semantic modules."
clauses = ["expr.ref", "expr.sub", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_member_access.cppm"]
*/
import semantic_member_access;

static_assert(sum_pt(Point{20, 22}) == 42);
static_assert(Rect{{10, 5}, {3, 32}}.corner_sum() == 42);
static_assert(pair_sum(Pair<int>{19, 23}) == 42);
static_assert(Wrap<int>{{20, 22}}.sum() == 42);
static_assert(Wrap<int>{{0, 0}}.sum_arg(Pair<int>{20, 22}) == 42);
static_assert(Vec<int, 3>{{10, 20, 42}}.get(2) == 42);

constexpr int check_ptr() {
  Point p{42, 0};
  int a[3]{10, 42, 20};
  return arrow_x(&p) + at(a, 1) - first_elem(a);
}
static_assert(check_ptr() == 74);

int main() {
  Point p{42, 0};
  int a[3]{10, 42, 20};
  Vec<int, 3> v{{10, 20, 42}};
  if (sum_pt(Point{20, 22}) != 42 || arrow_x(&p) != 42 || at(a, 1) != 42 ||
      first_elem(a) != 10 || Rect{{10, 5}, {3, 32}}.corner_sum() != 42 ||
      pair_sum(Pair<int>{19, 23}) != 42 || Wrap<int>{{20, 22}}.sum() != 42 ||
      Wrap<int>{{0, 0}}.sum_arg(Pair<int>{20, 22}) != 42)
    return 1;
  return v.get(2);
}
