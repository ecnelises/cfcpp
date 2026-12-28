/* cf-test
purpose = "A fixed type default must determine the same value as the explicit argument."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, int V = sizeof(T)>
concept Good = V > 0;
template<class T>
  requires Good<int, 3>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<int> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
