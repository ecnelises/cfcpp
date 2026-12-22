/* cf-test
purpose = "Textually identical independent expressions do not denote the same atomic constraint"
clauses = ["temp.constr.atomic","temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T>
  requires(sizeof(T) > 0)
int f(T) {
  return 1;
}
template <class T>
  requires(sizeof(T) > 0) && true
int f(T) {
  return 42;
}
int main() {
  return f(9); // cf-fail
}
