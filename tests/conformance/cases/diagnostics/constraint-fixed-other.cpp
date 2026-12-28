/* cf-test
purpose = "Distinct fixed types with different sizes do not produce identical mapped constants."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<double> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
