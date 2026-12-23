/* cf-test
purpose = "Keep deleted copy assignment in overload resolution when a move is declared"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct S {
  int n;
  S(int i) : n(i) {}
  S(S &&) = default;
  operator int() const { return n; }
  S &operator=(int) { return *this; }
};
int main() {
  S a{1}, b{2};
  a = b; // cf-fail
  return 0;
}
