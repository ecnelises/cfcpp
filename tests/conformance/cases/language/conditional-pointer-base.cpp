/* cf-test
purpose = "Composite pointer formation adds qualifiers and adjusts a secondary base address"
clauses = ["expr.cond","expr.type","conv.ptr","expr.eq"]
mode = "run"
result = 42
*/
struct A {
  int a;
};
struct B {
  int b;
};
struct D : A, B {};
int main() {
  D d{{1}, {42}};
  const B *b = &d;
  auto p = true ? &d : b;
  return p == &d && b == &d ? p->b : 0;
}
