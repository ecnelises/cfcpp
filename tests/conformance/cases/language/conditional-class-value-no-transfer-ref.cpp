/* cf-test
purpose = "Select a directly bound glvalue without copying it."
clauses = ["expr.cond"]
mode = "run"
result = 42
*/
struct S {
  int i;
  S(int i) : i(i) {}
  S(const S &) = delete;
  operator int() const { return 0; }
};
int f(bool flag) {
  S s{42};
  const S c{42};
  return (flag ? s : c).i;
}
int main() { return f(false) + f(true) - 42; }
