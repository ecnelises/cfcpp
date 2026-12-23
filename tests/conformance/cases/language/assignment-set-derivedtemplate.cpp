/* cf-test
purpose = "Prefer a forwarding assignment to a derived-to-base conversion"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct B {
  int n;
  template <class T> B &operator=(T &&) {
    n = 42;
    return *this;
  }
};
struct D : B {};
int main() {
  B a{};
  D b{{1}};
  a = b;
  return a.n;
}
