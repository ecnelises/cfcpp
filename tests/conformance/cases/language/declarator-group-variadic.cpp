/* cf-test
purpose = "Preserve an ellipsis in a grouped parameter list."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
int main() {
  int(pick(...));
  static_assert(__is_same(decltype(pick), int(...)));
  return 42;
}
