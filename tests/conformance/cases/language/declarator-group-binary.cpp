/* cf-test
purpose = "Inspect the entire parameter candidate before choosing a call."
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
  int k = 40;
  void(assign(k + 1));
  return n == 42 ? 42 : 1;
}
