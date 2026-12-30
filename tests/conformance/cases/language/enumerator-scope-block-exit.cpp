/* cf-test
purpose = "Preserve an outer local variable when the inner enum scope ends."
clauses = ["dcl.enum", "basic.scope.block"]
mode = "run"
result = 42
*/
int main() {
  constexpr int A = 40;
  {
    enum E { A = 2, B = A + 40 };
    if (B != 42)
      return 1;
  }
  return A + 2;
}
