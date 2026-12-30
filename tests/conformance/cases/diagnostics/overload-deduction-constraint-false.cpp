/* cf-test
purpose = "Reject the outer constraint after deduction."
clauses = ["temp.deduct.call", "temp.constr.constr"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T>
  requires(sizeof(T) < 4)
int g(T (*p)(T)) {
  return p(41);
}
int main() { return g(f); } // cf-fail
