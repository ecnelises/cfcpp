/* cf-test
purpose = "Declare a function taking a pointer to another function."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
int main() {
  int(pick(int (*p)(int)));
  static_assert(__is_same(decltype(pick), int(int (*)(int))));
  return 42;
}
