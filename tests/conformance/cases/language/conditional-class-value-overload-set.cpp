/* cf-test
purpose = "Keep unrelated conversion overloads out of class result formation."
clauses = ["expr.cond"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator int() const { return 0; }
  operator double() const { return 0.0; }
};
S get() { return {42}; }
int f(bool v) {
  S a{42};
  const S c{42};
  S x = v ? get() : c;
  return x.i;
}
int main() { return f(true) + f(false) - 42; }
