/* cf-test
purpose = "Skip a discarded expansion as one complete statement"
clauses = ["stmt.expand", "stmt.if"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  if constexpr (false)
    template for (auto x : {1}) { return x; }
  else {
    return 42;
  }
}
