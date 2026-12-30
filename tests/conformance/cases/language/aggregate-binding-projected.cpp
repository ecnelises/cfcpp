/* cf-test
purpose = "Retain both reference elements of the selected enclosing aggregate."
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
bool choose() { return false; }
struct E {
  R p, q;
};
const R &r = choose() ? E{{D(9).b}, {D(3).b}}.p : E{{D(5).a}, {D(41).b}}.q;
int main() {
  if (live != 2)
    return 1;
  return r.x;
}
