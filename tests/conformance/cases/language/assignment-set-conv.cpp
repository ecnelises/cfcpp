/* cf-test
purpose = "Prefer an exact implicit copy over conversion to a scalar"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
  operator int() const { return n; }
  S &operator=(int v) {
    n = 1;
    return *this;
  }
};
int main() {
  S a{0}, b{42};
  a = b;
  return a.n;
}
