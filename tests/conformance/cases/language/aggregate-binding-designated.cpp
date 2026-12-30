/* cf-test
purpose = "Retain the value of a reference element initialized by a designator."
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
struct R {
  int n;
  const D &d;
};
R r{.n = 1, .d = D(41)};
int main() {
  if (live != 1)
    return 1;
  return r.n + r.d.v;
}
