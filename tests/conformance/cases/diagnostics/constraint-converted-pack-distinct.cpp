/* cf-test
purpose = "A single differing pack argument prevents atomic constraint identity."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<int... N> struct Sum {};
template<int... N> using Alias = Sum<(2 * N)...>;
template<class T>
  requires Good<Box<T, Sum<2, 3, 6>>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Box<T, Alias<1, 2, 3>>> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(1); // cf-fail
}
