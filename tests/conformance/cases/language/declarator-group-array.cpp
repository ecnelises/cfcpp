/* cf-test
purpose = "Preserve the array type of a grouped block declaration."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
int main() {
  int(v[2]);
  static_assert(__is_same(decltype(v), int[2]));
  return 42;
}
