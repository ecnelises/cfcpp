/* cf-test
purpose = "Compose an alias expression at the type of sizeof without losing its operand grouping."
clauses = ["temp.constr.atomic", "temp.type", "dcl.type.decltype"]
mode = "run"
result = 42
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class T, decltype(sizeof(1)) N> struct Set {};
template<class T, decltype(sizeof(1)) N> using Alias = Set<T, 2 * N>;
template<class T>
  requires Good<Set<T, 2 * (sizeof(T) + 1)>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<T, sizeof(T) + 1>> && true)
int choose(T) {
  return 42;
}
int main() { return choose(1); }
