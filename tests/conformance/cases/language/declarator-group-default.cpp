/* cf-test
purpose = "Keep a braced initializer in a grouped function's default argument."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
struct A {
  int n;
};

int main() {
  int(pick(int n = A{42}.n));
  static_assert(__is_same(decltype(pick), int(int)));
  return 42;
}
