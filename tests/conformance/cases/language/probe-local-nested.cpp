/* cf-test
purpose = "Nested expression retries in a block restore each level independently."
clauses = ["basic.scope.block", "expr.type.conv", "expr.sizeof"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  {
    int n = 1;
    int m = (int(n) + (int(2) + n));
    static_assert(sizeof(int(m)) == sizeof(int));
  }
  return n;
}
