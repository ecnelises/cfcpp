/* cf-test
purpose = "A dependent arithmetic operand keeps the composed expression dependent."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int N>
concept Positive = N > 0;
template<class T, int N>
concept Via = Positive<sizeof(T) + N>;
template<class T>
  requires Positive<7>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int, sizeof(T) - 1> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
