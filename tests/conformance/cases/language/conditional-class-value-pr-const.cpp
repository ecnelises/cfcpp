/* cf-test
purpose = "Preserve a class prvalue paired with a const lvalue."
clauses = ["expr.cond", "class.conv.fct"]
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
  S x = v ? get() : c;
  return x.i;
}
int main() { return f(true) + f(false) - 42; }
