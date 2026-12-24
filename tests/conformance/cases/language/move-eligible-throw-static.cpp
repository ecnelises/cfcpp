/* cf-test
purpose = "Exclude a block static in the innermost try block."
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
    static X a;
    throw a;
  } catch (const X &e) {
    return e.n + 41;
  }
  return 0;
}
