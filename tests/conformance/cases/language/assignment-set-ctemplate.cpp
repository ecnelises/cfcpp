/* cf-test
purpose = "Use a non-template copy on an equally matched const source"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
  template <class T> S &operator=(T &&) {
    n = 1;
    return *this;
  }
};
int main() {
  S a{1};
  const S b{42};
  a = b;
  return a.n;
}
