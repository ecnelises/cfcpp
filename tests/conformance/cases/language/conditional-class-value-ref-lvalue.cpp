/* cf-test
purpose = "Keep reference conversion out of result initialization in reverse order."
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
  S x = v ? c : static_cast<S &&>(a);
  return x.i;
}
int main() { return f(true) + f(false) - 42; }
