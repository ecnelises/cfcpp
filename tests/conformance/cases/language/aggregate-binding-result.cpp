/* cf-test
purpose = "Follow the selected aggregate result of a conditional prvalue."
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
bool choose() { return false; }
const Q &q = choose() ? Q{D(11)} : Q{D(42)};
int main() {
  if (live != 1)
    return 1;
  return q.d.a;
}
