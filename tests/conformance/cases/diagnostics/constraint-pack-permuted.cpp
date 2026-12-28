/* cf-test
purpose = "The same concrete input cannot make a parameter exchanged with a fixed type equivalent."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.alias", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class... U> using Alias = Box<U...>;
template<class T>
  requires Good<Box<int, T>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<T, int>> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(1); // cf-fail
}
