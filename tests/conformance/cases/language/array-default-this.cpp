/* cf-test
purpose = "Read the current earlier field through this in a default array initializer."
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
*/
struct A {
  int n = 21;
  int a[2]{n, n};
};
constexpr A a{.n = 7};
static_assert(a.a[0] == 7);
int main() {
  A x{};
  return x.a[0] + x.a[1];
}
