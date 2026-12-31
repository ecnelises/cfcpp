/* cf-test
purpose = "Convert the selected object to an integer at the enclosing initialization."
clauses = ["expr.cond", "class.conv.fct"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator int() const { return 42; }
};
int f(bool v) {
  const S c{42};
  int a = v ? S{42} : c;
  return a;
}
int main() { return f(true) + f(false) - 42; }
