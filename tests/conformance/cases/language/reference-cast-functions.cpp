/* cf-test
purpose = "Recover the original function through another function reference."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int f() { return 42; }
using F = int();
using G = unsigned();
int main() {
  auto &g = (G &)f;
  auto &h = (F &)g;
  return &h == &f ? h() : 1;
}
