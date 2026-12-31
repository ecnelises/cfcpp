/* cf-test
purpose = "Prefer a declaration with an adjusted function parameter."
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
  void(assign(int()));
  return n == 0 ? 42 : 1;
}
