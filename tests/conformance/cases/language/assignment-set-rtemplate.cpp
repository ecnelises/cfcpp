/* cf-test
purpose = "Use a non-template move over an equally matching forwarding operator"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
  template <class T> S &operator=(T &&) {
    n = 0;
    return *this;
  }
};
int main() {
  S a{1};
  a = S{42};
  return a.n;
}
