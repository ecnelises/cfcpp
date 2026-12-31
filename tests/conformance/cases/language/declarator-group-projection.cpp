/* cf-test
purpose = "Evaluate a member projection in a call used as an expression."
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
  int(assign(A{41}.value));
  return n == 42 ? 42 : 1;
}
