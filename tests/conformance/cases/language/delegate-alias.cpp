/* cf-test
purpose = "A class alias can delegate to the constructor initializing a reference member"
clauses = ["class.base.init","dcl.init.ref"]
mode = "run"
result = 42
*/
struct A {
  using Self = A;
  int &n;
  A(int &x) : n(x) {}
  A(int &x, int y) : Self{x} { n += y; }
};
int main() {
  int i = 40;
  A a(i, 2);
  return i;
}
