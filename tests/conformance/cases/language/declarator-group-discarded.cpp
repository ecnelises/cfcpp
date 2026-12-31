/* cf-test
purpose = "Discard the result of a nested functional conversion."
clauses = ["stmt.ambig", "expr.type.conv"]
mode = "run"
result = 42
*/
int n;
struct A {
  int value;
};
int assign(int x) { return n = x + 1; }
int main() {
  void(void(assign(41)));
  return n == 42 ? 42 : 1;
}
