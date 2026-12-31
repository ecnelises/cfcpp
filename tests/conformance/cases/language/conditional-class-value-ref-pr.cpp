/* cf-test
purpose = "Avoid a conversion to a scalar reference on a class prvalue."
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
  S x = v ? get() : c;
  return x.i;
}
int main() { return f(true) + f(false) - 42; }
