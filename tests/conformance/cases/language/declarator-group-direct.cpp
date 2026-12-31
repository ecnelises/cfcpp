/* cf-test
purpose = "Treat a numeric suffix after a parenthesized name as a direct initializer."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
int main() {
  int(v)(42);
  static_assert(__is_same(decltype(v), int));
  return 42;
}
