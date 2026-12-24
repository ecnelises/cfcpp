/* cf-test
purpose = "Move a variable declared in an if initializer."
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
    if (X a; true)
      throw a;
  } catch (const X &e) {
    return e.n;
  }
  return 0;
}
