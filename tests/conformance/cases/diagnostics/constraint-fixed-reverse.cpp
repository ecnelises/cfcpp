/* cf-test
purpose = "Do not fold a positional size expression on the left into a fixed mapping on the right."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<sizeof(T)>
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
