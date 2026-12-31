/* cf-test
purpose = "Check both operands of a class conditional with a deleted copy constructor."
clauses = ["expr.cond", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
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
  return (flag ? static_cast<S &&>(s) : c).i; // cf-fail
}
int main() { return f(false) + f(true) - 42; }
