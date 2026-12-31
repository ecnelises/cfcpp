/* cf-test
purpose = "Match a const lvalue with a non-const xvalue."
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
  S x = v ? c : static_cast<S &&>(a);
  return x.i;
}
int main() { return f(true) + f(false) - 42; }
