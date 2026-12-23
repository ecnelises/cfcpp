/* cf-test
purpose = "Keep a constrained reference and a value parameter unordered."
clauses = ["temp.func.order", "temp.constr.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T>
  requires(sizeof(T) > 0)
int pick(const T &) {
  return 1;
}
template <class T> int pick(T) { return 42; }
int main() {
  int i = 0;
  return pick(i); // cf-fail
}
