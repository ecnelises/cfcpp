/* cf-test
purpose = "Retain both a temporary aggregate bound by a static reference and the source of its reference member."
clauses = ["dcl.init.aggr", "class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int a, b;
  D(int v) : a(v), b(v + 1) { ++live; }
  ~D() { --live; }
};
struct R {
  const int &x;
};
int main() {
  static const R &r = R{D(42).a};
  if (live != 1)
    return 1;
  return r.x;
}
