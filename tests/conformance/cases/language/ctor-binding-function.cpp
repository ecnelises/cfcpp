/* cf-test
purpose = "Bind a reference member through a function returning a reference."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
int n = 42;
const int &get() { return n; }
struct A {
  const int &r;
  A() : r(get()) {}
};
int main() {
  A a;
  return a.r;
}
