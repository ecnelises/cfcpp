/* cf-test
purpose = "Make the if initializer visible in both arms."
clauses = ["stmt.if", "basic.scope.block"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (int n = 42; true)
    return n;
  else
    return n + 1;
}
