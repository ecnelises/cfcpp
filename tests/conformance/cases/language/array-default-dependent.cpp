/* cf-test
purpose = "Restore a dependent value-initialized array along with a nonzero sibling."
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T x[3]{};
  T y{42};
};
constexpr A<int> a{};
static_assert(a.x[2] == 0);
int main() {
  A<int> b{1, 2, 3, 4};
  b = A<int>{};
  return b.x[1] + b.y;
}
