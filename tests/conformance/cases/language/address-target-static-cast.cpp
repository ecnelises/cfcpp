/* cf-test
purpose = "Select a concrete overload by a static cast on its address."
clauses = ["expr.static.cast","over.over"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f(double) {}
int main() {
  auto p = static_cast<int (*)(int)>(&f);
  return p(41);
}
