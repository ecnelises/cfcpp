/* cf-test
purpose = "Reject a positional permutation for ordinary functions."
clauses = ["temp.func.order", "temp.constr.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T, class U>
  requires(sizeof(T) > 0)
int pick(T, U) {
  return 1;
}
template <class A, class B> int pick(B, A) { return 42; }
int main() {
  return pick(1, 2); // cf-fail
}
