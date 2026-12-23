/* cf-test
purpose = "Keep function templates with extra defaulted template parameters unordered."
clauses = ["temp.func.order", "temp.constr.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T, class U = int>
  requires(sizeof(U) > 0)
int pick(T) {
  return 1;
}
template <class T> int pick(T) { return 42; }
int main() {
  return pick(1); // cf-fail
}
