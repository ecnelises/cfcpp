/* cf-test
purpose = "Permit an implicit constructor to bind a reference member to static storage."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
int i = 42;
struct A {
  const int &r = i;
};
int main() {
  A a;
  return a.r;
}
