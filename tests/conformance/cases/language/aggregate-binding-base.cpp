/* cf-test
purpose = "Extend an initializer in a base subaggregate."
clauses = ["dcl.init.aggr"]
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
struct R : Q {
  int n;
};
R a{{D(40)}, 2};
int main() {
  if (live != 1)
    return 1;
  return a.d.v + a.n;
}
