/* cf-test
purpose = "Infer an lvalue reference only from the selected return."
clauses = ["dcl.spec.auto", "dcl.ref"]
mode = "run"
result = 42
*/
auto &f() {
  if constexpr (false)
    return 4;
  static int x = 42;
  return x;
}
int main() { return f(); }
