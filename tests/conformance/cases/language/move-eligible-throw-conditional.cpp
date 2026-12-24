/* cf-test
purpose = "Preserve the value category of a conditional expression."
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
int main() {
  try {
    X a;
    throw(a.n ? a : a);
  } catch (const X &e) {
    return e.n + 41;
  }
  return 0;
}
