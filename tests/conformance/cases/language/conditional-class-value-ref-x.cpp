/* cf-test
purpose = "Retain the selected class for an xvalue with a reference conversion."
clauses = ["expr.cond"]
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
  S x = v ? static_cast<S &&>(a) : c;
  return x.i;
}
int main() { return f(true) + f(false) - 42; }
