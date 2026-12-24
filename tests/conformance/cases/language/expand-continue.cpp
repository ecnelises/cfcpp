/* cf-test
purpose = "A continue names the enclosing ordinary loop"
clauses = ["stmt.expand", "stmt.cont"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int sum = 0;
  for (int i = 0; i < 4; ++i) {
    template for (int x : {1, 2, 3}) {
      if (x == 2)
        continue;
      sum += x;
    }
    return 1;
  }
  return sum + 38;
}
