/* cf-test
purpose = "A later symbolic pack element cannot reuse the fixed type of its predecessor."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int... Vs>
concept Many = ((Vs > 0) && ...);
template<class... Ts>
concept Via = Many<sizeof(Ts)...>;
template<class T>
  requires Many<4, 4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int, T> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
