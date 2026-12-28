/* cf-test
purpose = "An empty pack has a different mapping from a singleton even if both folds are true."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int... Vs>
concept Many = ((Vs > 0) && ...);
template<class... Ts>
concept Via = Many<sizeof(Ts)...>;
template<class T>
  requires Many<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
