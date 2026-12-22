/* cf-test
purpose = "Distinct parameter mappings remain distinct even for identical concrete arguments"
clauses = ["temp.constr.atomic","temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T>
concept A = sizeof(T) > 0;
template <class T, class U>
  requires A<T>
int f(T, U) {
  return 1;
}
template <class T, class U>
  requires A<U> && true
int f(T, U) {
  return 42;
}
int main() {
  return f(9, 9); // cf-fail
}
