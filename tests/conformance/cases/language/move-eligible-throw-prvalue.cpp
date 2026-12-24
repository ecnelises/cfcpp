/* cf-test
purpose = "Do not invoke the additional checked copy for a prvalue."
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
    throw X{42};
  } catch (const X &e) {
    return e.n;
  }
  return 0;
}
