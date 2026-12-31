/* cf-test
purpose = "Allow grouping around both the function name and its parameter list."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
int main() {
  int((pick)(int n));
  static_assert(__is_same(decltype(pick), int(int)));
  return 42;
}
