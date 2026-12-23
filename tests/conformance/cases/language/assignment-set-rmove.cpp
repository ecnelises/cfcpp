/* cf-test
purpose = "Call a user assignment restricted to an lvalue object"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
  S &operator=(const S &s) & {
    n = s.n + 1;
    return *this;
  }
};
int main() {
  S a{0}, b{41};
  a = b;
  return a.n;
}
