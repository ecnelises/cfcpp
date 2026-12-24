/* cf-test
purpose = "Discard a branch depending on the current reflection"
clauses = ["expr.reflect", "stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
using I = decltype(^^::);
int main() {
  template for (constexpr I t : {^^char, ^^int}) {
    if constexpr (t == ^^int)
      return 42;
  }
  return 0;
}
