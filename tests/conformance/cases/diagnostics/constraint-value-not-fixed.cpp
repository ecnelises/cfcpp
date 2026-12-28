/* cf-test
purpose = "A dependent size expression is distinct from a fixed value even when the chosen argument makes them equal."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class T, int N> struct Nest {};
template<class T>
  requires Good<Nest<T, 2>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, sizeof(T) / 2>> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(1); // cf-fail
}
