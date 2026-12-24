/* cf-test
purpose = "Preserve a namespace object on a throw outside a try block."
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
X a;
void fail() { throw a; }
int main() {
  try {
    fail();
  } catch (const X &e) {
    return e.n == 1 ? a.n : 0;
  }
  return 0;
}
