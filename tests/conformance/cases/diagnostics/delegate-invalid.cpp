/* cf-test
purpose = "A delegating initializer cannot appear alongside any other member initializer"
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.class.delegate"
*/
struct A {
  int n;
  A(int i) : n(i) {}
  A() : A(0), n(1) {} // cf-fail
};
int main() {
  A a;
  return 0;
}
