/* cf-test
purpose = "A C-style cast may combine base adjustment and removal of a pointee qualifier."
clauses = ["expr.cast", "expr.static.cast", "expr.const.cast"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B { int y; };
struct D : A, B {};
int main() {
  D value{{1}, {42}};
  const volatile D* p = &value;
  B* q = (B*)p;
  return q == static_cast<B*>(&value) ? q->y : 0;
}
