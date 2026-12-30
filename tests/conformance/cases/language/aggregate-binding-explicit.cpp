/* cf-test
purpose = "Retain the address of an explicitly constructed literal object."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct A {
  explicit constexpr A(int n) : val(n) {}
  int val;
};
struct R {
  const A &inner;
};
constexpr R r{A(42)};
int main() { return r.inner.val; }
