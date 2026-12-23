/* cf-test
purpose = "Require corresponding type and value parameters in template heads."
clauses = ["temp.func.order", "temp.constr.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T, int N = 1>
  requires(N > 0)
int pick(T) {
  return 1;
}
template <class T, class U = int> int pick(T) { return 42; }
int main() {
  return pick(1); // cf-fail
}
