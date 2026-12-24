/* cf-test
purpose = "Instantiate nested enumerations in the enclosing constant scope"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 0;
  template for (constexpr int x : {1, 2, 3}) {
    template for (constexpr int y : {x, x + 1}) { n += sizeof(char[x * y]); }
  }
  return n + 8;
}
