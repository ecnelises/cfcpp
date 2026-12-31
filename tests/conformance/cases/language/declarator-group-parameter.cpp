/* cf-test
purpose = "Allow several pairs of parentheses around a parameter name."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
int main() {
  int fn(int((n)));
  static_assert(__is_same(decltype(fn), int(int)));
  return 42;
}
