/* cf-test
purpose = "A fixed and a symbolic type mapping do not commute even if both happen to supply int."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, int N>
concept Positive = N > 0;
template<class T, class U>
concept Via = Positive<T, sizeof(U)>;
template<class T>
  requires Positive<T, 4>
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
