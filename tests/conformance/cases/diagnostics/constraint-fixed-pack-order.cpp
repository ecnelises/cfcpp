/* cf-test
purpose = "The ordering of mapped type pack elements participates in identity."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int... Vs>
concept Many = ((Vs > 0) && ...);
template<class... Ts>
concept Via = Many<sizeof(Ts)...>;
template<class T>
  requires Many<1, 4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int, char> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
