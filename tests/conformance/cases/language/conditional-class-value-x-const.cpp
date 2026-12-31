/* cf-test
purpose = "Initialize the result from an xvalue or const lvalue."
clauses = ["expr.cond", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator unsigned long long() const { return 0; }
};
S get() { return {42}; }
int f(bool v) {
  S a{42};
  const S c{42};
  S x = v ? static_cast<S &&>(a) : c;
  return x.i;
}
int main() { return f(true) + f(false) - 42; }
