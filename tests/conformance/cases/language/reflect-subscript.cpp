/* cf-test
purpose = "A globally qualified subscript still begins with a bracket"
clauses = ["expr.reflect", "lex.pptoken"]
mode = "run"
result = 42
years = [26]
*/
constexpr int x = 1;
int main() {
  int a[2] = {0, 42};
  return a[::x];
}
