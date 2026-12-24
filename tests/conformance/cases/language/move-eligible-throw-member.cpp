/* cf-test
purpose = "A member access is not an eligible exception operand."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X(int i = 42) : n(i) {}
  X(const X &) : n(1) {}
  X(X &&x) : n(x.n) { x.n = 2; }
};
struct B {
  X x;
};
int main() {
  try {
    B b;
    throw b.x;
  } catch (const X &e) {
    return e.n + 41;
  }
  return 0;
}
