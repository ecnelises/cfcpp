/* cf-test
purpose = "Include omitted defaulted function parameters when checking correspondence."
clauses = ["temp.func.order", "temp.constr.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T>
  requires(sizeof(T) > 0)
int pick(T, int = 1) {
  return 1;
}
template <class T> int pick(T) { return 42; }
int main() {
  return pick(1); // cf-fail
}
