/* cf-test
purpose = "Substitute a dependent sum as the complete operand of multiplication in an alias."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class U>
concept Good = sizeof(U) > 0;
template<int N> struct Set {};
template<int N> using Alias = Set<2 * N>;
template<int I>
  requires Good<Set<2 * (I + 1)>>
int choose() {
  return 1;
}
template<int N>
  requires(Good<Alias<N + 1>> && true)
int choose() {
  return 42;
}
int main() { return choose<3>(); }
