/* cf-test
purpose = "Treat decltype as a valid parameter specifier."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
struct A {
  int n;
};

int main() {
  int(pick(decltype(A{}.n)));
  static_assert(__is_same(decltype(pick), int(int)));
  return 42;
}
