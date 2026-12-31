/* cf-test
purpose = "Accept an expression containing braces in an array bound."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
struct A {
  int n;
};

int main() {
  int(v[sizeof(A{0})]);
  static_assert(__is_same(decltype(v), int[sizeof(int)]));
  return 42;
}
