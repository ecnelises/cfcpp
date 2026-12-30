/* cf-test
purpose = "Extend a projected member through a namespace-scope aggregate element."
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
R r{D(42).a};
int main() {
  if (live != 1)
    return 1;
  return r.x;
}
