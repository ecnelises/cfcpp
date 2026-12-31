/* cf-test
purpose = "Preserve the class when only the third operand can convert to a reference."
clauses = ["expr.cond", "class.conv.fct"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator int &() { return i; }
};
S get() { return {42}; }
int f(bool v) {
  S a{42};
  const S c{42};
  S x = v ? c : get();
  return x.i;
}
int main() { return f(true) + f(false) - 42; }
