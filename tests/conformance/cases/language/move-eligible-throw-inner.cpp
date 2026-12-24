/* cf-test
purpose = "Keep the enclosing object alive after the inner handler."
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
    try {
      throw a;
    } catch (const X &e) {
      if (e.n != 1)
        return 0;
    }
    throw a;
  } catch (const X &e) {
    return e.n;
  }
  return 0;
}
