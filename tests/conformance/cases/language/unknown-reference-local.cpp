/* cf-test
purpose = "Pass a local by reference to a function independent of its argument."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
constexpr int answer(const int &) { return 42; }
int main() {
  int x = 1;
  constexpr int n = answer(x);
  return n;
}
