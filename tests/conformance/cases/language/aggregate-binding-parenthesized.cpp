/* cf-test
purpose = "Destroy a reference element's temporary at full-expression end for parentheses."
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
  static R r(D(42).a);
  return live ? 1 : 42;
}
