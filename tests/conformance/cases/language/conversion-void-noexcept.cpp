/* cf-test
purpose = "Test the nonthrowing empty braced conversion in an unevaluated operand."
clauses = ["expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  static_assert(noexcept(void{}));
  return 42;
}
