/* cf-test
purpose = "Use the written mem-initializer even when the default would have been invalid."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct A {
  A() = default;
  A(const int &x) : r(x) {}
  const int &r = 42;
};
int main() {
  int x = 42;
  A a(x);
  return a.r;
}
