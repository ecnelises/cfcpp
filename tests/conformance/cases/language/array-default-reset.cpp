/* cf-test
purpose = "Apply a braced array member initializer once when reconstructing an aggregate."
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
*/
struct A {
  int a[2]{40, 2};
};
constexpr int answer() {
  A x{7, 8};
  x = A{};
  return x.a[0] + x.a[1];
}
static_assert(answer() == 42);
int main() { return answer(); }
