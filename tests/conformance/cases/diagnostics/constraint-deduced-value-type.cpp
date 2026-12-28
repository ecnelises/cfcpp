/* cf-test
purpose = "Equal magnitudes of different deduced types name different specializations of a placeholder constant parameter."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class T, auto N> struct Nest {};
template<class T>
  requires Good<Nest<T, 2u>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, 2>> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(1); // cf-fail
}
