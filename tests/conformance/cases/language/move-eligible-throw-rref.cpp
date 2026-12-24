/* cf-test
purpose = "Move an rvalue reference parameter into the exception object."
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
void fail(X &&a) { throw(a); }
int main() {
  try {
    fail(X{});
  } catch (const X &e) {
    return e.n;
  }
  return 0;
}
