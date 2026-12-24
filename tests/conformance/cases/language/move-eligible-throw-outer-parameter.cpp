/* cf-test
purpose = "Preserve a parameter across the try statement on its path to a handler."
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
int run(X a) {
  try {
    throw a;
  } catch (const X &e) {
    return e.n == 1 ? a.n : 0;
  }
  return 0;
}
int main() { return run({}); }
