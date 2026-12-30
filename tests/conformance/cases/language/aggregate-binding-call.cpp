/* cf-test
purpose = "Do not propagate lifetime extension through a function returning a reference."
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
const D &id(const D &d) { return d; }
Q q{id(D(42))};
int main() { return live == 0 ? 42 : 2; }
