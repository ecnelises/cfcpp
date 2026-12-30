/* cf-test
purpose = "Use a constructor parameter that hides a local from the enclosing function."
clauses = ["basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  int n = 0;
  struct L {
    int x;
    L(int n) : x(n) {}
  };
  return L{42}.x;
}
