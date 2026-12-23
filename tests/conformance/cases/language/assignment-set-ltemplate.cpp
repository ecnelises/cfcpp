/* cf-test
purpose = "Prefer a forwarding operator for a nonconst lvalue to adding const"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
  template <class T> S &operator=(T &&) {
    n = 42;
    return *this;
  }
};
int main() {
  S a{1}, b{2};
  a = b;
  return a.n;
}
