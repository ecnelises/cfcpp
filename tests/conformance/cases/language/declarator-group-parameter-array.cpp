/* cf-test
purpose = "Adjust an array parameter with a parenthesized name."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
int main() {
  int fn(int((n))[2]);
  static_assert(__is_same(decltype(fn), int(int *)));
  return 42;
}
