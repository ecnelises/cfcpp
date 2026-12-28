/* cf-test
purpose = "Retain the deduced type when two auto arguments have equal numeric values."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<auto N>
concept Good = N > 0;
template<class T>
concept Via = Good<sizeof(T)>;
template<class T>
  requires Good<int(sizeof(int))>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
