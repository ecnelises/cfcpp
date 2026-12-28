/* cf-test
purpose = "Do not substitute the deduced pack before comparing a symbolic expansion with two fixed types."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.alias", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class... U> using Alias = Box<U...>;
template<class... T>
  requires Good<Box<int, int>>
int choose(T...) {
  return 1;
}
template<class... T>
  requires(Good<Alias<T...>> && true)
int choose(T...) {
  return 42;
}
int main() {
  return choose(1, 2); // cf-fail
}
