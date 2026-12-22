/* cf-test
purpose = "A function lvalue can initialize a reference without a pointer conversion"
clauses = ["over.over"]
mode = "run"
result = 42
*/
int f(int n) { return n; }
int f(bool) { return 0; }
int main() {
  int (&p)(int) = f;
  return p(42);
}
