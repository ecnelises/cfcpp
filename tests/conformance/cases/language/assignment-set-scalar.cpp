/* cf-test
purpose = "Supply implicit copy assignment alongside a scalar assignment"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
  S &operator=(int v) {
    n = v - 1;
    return *this;
  }
};
int main() {
  S a{0}, b{42};
  a = b;
  return a.n;
}
