/* cf-test
purpose = "Deduce the class from the conditional initializer."
clauses = ["expr.cond", "dcl.spec.auto"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator int() const { return 0; }
};
int f(bool v) {
  const S c{42};
  auto a = v ? S{42} : c;
  return a.i;
}
int main() { return f(true) + f(false) - 42; }
