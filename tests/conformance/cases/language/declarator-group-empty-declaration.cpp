/* cf-test
purpose = "Prefer declaring a function to invoking an existing overload."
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
  void(assign());
  return n == 0 ? 42 : 1;
}
