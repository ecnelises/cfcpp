/* cf-test
purpose = "A nested lambda can capture each distinct variable"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 0;
  template for (auto v : {1, 2, 3, 4, 5, 6}) {
    auto f = [&]() { return v; };
    n += f();
  }
  return n * 2;
}
