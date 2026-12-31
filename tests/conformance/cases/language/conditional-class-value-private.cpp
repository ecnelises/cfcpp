/* cf-test
purpose = "Avoid accessing an unrelated private scalar conversion."
clauses = ["expr.cond", "class.access"]
mode = "run"
result = 42
*/
struct S {
  int i;

private:
  operator int() const { return 0; }
};
int f(bool flag) {
  S s{42};
  const S c{42};
  return (flag ? S{42} : c).i;
}
int main() { return f(false) + f(true) - 42; }
