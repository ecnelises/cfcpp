/* cf-test
purpose = "Use a designated reference member and omit the default initializer."
clauses = ["class.base.init", "dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  const int &r = 42;
  int x;
};
int main() {
  int i = 40;
  A a{.r = i, .x = 2};
  return a.r + a.x;
}
