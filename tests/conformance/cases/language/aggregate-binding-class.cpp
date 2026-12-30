/* cf-test
purpose = "Keep a class prvalue bound by a reference element alive until termination."
clauses = ["dcl.init.aggr"]
mode = "run"
result = 42
*/
int live;
struct D {
  int a, b;
  D(int v) : a(v), b(v + 1) { ++live; }
  ~D() { --live; }
};
struct Q {
  const D &d;
};
Q q{D(42)};
int main() {
  if (live != 1)
    return 1;
  return q.d.a;
}
