/* cf-test
purpose = "Bind an aggregate element directly to a lambda's class result object."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int a, b;
  D(int v) : a(v), b(v + 1) { ++live; }
  ~D() { --live; }
};
auto make = [](int x) { return D(x); };
struct P {
  const D &d;
  int n;
};
P p{make(41), 1};
int main() {
  if (live != 1)
    return 1;
  return p.d.a + p.n;
}
