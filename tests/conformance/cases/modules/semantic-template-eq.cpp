/* cf-test
purpose = "Preserve member and hidden-friend defaulted operator== (including by-value and noexcept) inside semantic class templates."
clauses = ["class.eq", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_eq.cppm"]
*/
import semantic_template_eq;

static_assert(Box<int>{42} == Box<int>{42} && Box<int>{1} != Box<int>{2});
static_assert(Pair<int, long>{1, 2} == Pair<int, long>{1, 2} &&
              Pair<int, long>{1, 2} != Pair<int, long>{1, 3});
static_assert(ValueEq<int>{7} == ValueEq<int>{7} &&
              ValueEq<int>{7} != ValueEq<int>{8} &&
              noexcept(ValueEq<int>{7} == ValueEq<int>{7}));

int main() {
  Box<int> a{42}, b{42}, c{1};
  Pair<int, long> p1{20, 22}, p2{20, 22}, p3{20, 99};
  ValueEq<int> v1{7}, v2{7};
  if (a != b || a == c || p1 != p2 || p1 == p3 || v1 != v2)
    return 1;
  return a.v;
}
