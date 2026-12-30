/* cf-test
purpose = "Construct a reference member and its owner under a common static guard."
clauses = ["class.temporary", "stmt.dcl"]
mode = "run"
result = 42
*/
int live;
struct D {
  int v;
  D(int x) : v(x) { ++live; }
  ~D() { --live; }
};
struct Q {
  const D &d;
};
int calls;
const Q &first(int v) {
  static Q q{D(v + ++calls)};
  return q;
}
int main() {
  auto &q = first(41);
  if (live != 1 || &q.d != &first(3).d || calls != 1)
    return 2;
  return q.d.v;
}
