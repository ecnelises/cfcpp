/* cf-test
purpose = "The target pointer selects the overload with identical parameters"
clauses = ["over.over"]
mode = "run"
result = 42
*/
int f(char) { return 1; }
int f(int n) { return n; }
int main() {
  int (*p)(int) = f;
  return p(42);
}
