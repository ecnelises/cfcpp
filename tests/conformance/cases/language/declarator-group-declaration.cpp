/* cf-test
purpose = "Parse a block declaration with parentheses around a function declarator."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
int main() {
  int(pick(int));
  static_assert(__is_same(decltype(pick), int(int)));
  return 42;
}
