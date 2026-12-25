/* cf-test
purpose = "Preserve hidden and deleted defaulted friend operator== declarations across semantic module interfaces."
clauses = ["class.compare.default", "class.friend", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_friend_defaulted_eq.cppm"]
*/
import semantic_friend_defaulted_eq;

constexpr bool check_const() {
  Point a(20, 22);
  Point b(20, 22);
  Point c(20, 0);
  ns::Val v1{7}, v2{7}, v3{8};
  return (a == b) && !(a != b) && (c == 20) && (20 == c) && (c != 21) &&
         (21 != c) && (v1 == v2) && (v1 != v3);
}

static_assert(check_const());

template <class T>
concept EqComparable = requires(const T &a, const T &b) { a == b; };
static_assert(EqComparable<Point>);
static_assert(EqComparable<ns::Val>);
static_assert(!EqComparable<RefHolder>);

int main() {
  Point a(20, 22);
  Point b(20, 0);
  if (!(a == Point(20, 22)) || !(20 == b) || (b == 21))
    return 1;
  ns::Val v1{10}, v2{10};
  if (v1 != v2)
    return 2;
  int x = 42;
  RefHolder rh{x};
  return rh.r;
}
