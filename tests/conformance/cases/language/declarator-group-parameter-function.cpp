/* cf-test
purpose = "Preserve the suffix of a named function parameter."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct A {
  int n;
};

int main() {
  int fn(int((p))(A));
  static_assert(__is_same(decltype(fn), int(int (*)(A))));
  return 42;
}
