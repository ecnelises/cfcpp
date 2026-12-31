/* cf-test
purpose = "Copy from the selected volatile lvalue."
clauses = ["expr.cond"]
mode = "run"
result = 42
*/
struct S {
  int i;
  S(int i) : i(i) {}
  S(const volatile S &x) : i(x.i) {}
  operator int() const volatile { return 0; }
};
int f(bool flag) {
  S s{42};
  volatile S c{42};
  return (flag ? S{42} : c).i;
}
int main() { return f(false) + f(true) - 42; }
