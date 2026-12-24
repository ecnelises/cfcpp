/* cf-test
purpose = "Move a movable exception declaration when it is thrown by name."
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
    try {
      throw X{};
    } catch (X x) {
      x.n = 42;
      throw x;
    }
  } catch (const X &e) {
    return e.n;
  }
  return 0;
}
