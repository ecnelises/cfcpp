/* cf-test
purpose = "Apply one class conversion to reach the common class."
clauses = ["expr.cond"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator int() const { return 0; }
};
struct T {
  operator S() const { return {42}; }
};
int f(bool b) {
  const S c{42};
  return (b ? T{} : c).i;
}
int main() { return f(1) + f(0) - 42; }
