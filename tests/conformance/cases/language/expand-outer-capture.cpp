/* cf-test
purpose = "Preserve enclosing lambda captures"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 0;
  auto f = [&]() {
    template for (auto v : {20, 22}) { n += v; }
  };
  f();
  return n;
}
