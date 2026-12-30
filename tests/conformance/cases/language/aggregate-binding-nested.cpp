/* cf-test
purpose = "Follow the reference initialization through two levels of braces."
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
struct S {
  R r;
};
S s{{D(42).a}};
int main() {
  if (live != 1)
    return 1;
  return s.r.x;
}
