/* cf-test
purpose = "Select a member directly on the class result."
clauses = ["expr.cond", "expr.ref"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator int() const { return 0; }
};
int f(bool v) {
  const S c{42};
  return (v ? S{42} : c).i;
}
int main() { return f(true) + f(false) - 42; }
