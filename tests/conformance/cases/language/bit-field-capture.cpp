/* cf-test
purpose = "An init-capture retains a copy of the selected field."
clauses = ["class.bit","expr.prim.lambda"]
mode = "run"
result = 42
*/
struct S {
  int a : 4;
  int b : 7;
};
int main() {
  S s{2, 40};
  auto l = [n = s.b] { return n; };
  return s.a + l();
}
