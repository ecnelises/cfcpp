/* cf-test
purpose = "Bind a reference member to a persistent lvalue and observe a later update."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct A {
  const int &r;
  A(int &x) : r(x) {}
};
int main() {
  int x = 41;
  A a(x);
  ++x;
  return a.r;
}
