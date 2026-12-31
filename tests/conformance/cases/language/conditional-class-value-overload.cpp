/* cf-test
purpose = "Use the class overload after forming the conditional."
clauses = ["expr.cond", "over.match"]
mode = "run"
result = 42
*/
struct S {
  int n;
  operator int() const { return 0; }
};
int f(const S &) { return 42; }
int f(int) { return 1; }
int test(bool b) {
  const S c{2};
  return f(b ? S{1} : c);
}
int main() { return test(true) + test(false) - 42; }
