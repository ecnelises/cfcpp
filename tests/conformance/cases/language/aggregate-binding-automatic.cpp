/* cf-test
purpose = "Retain a list-bound object for the lifetime of a local aggregate."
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
struct R {
  const int &x;
};
int main() {
  R r{D(42).a};
  if (live != 1)
    return 1;
  return r.x;
}
