/* cf-test
purpose = "Parse a numeric call operand as an expression and preserve its side effect."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
int n;
struct A {
  int value;
};
int assign(int x) { return n = x + 1; }
int main() {
  void(assign(41));
  return n == 42 ? 42 : 1;
}
