/* cf-test
purpose = "Preserve the separate lifetime rules of brace initialization for aggregates."
clauses = ["class.base.init", "dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  const int &r = 42;
};
int main() {
  A a{};
  return a.r;
}
