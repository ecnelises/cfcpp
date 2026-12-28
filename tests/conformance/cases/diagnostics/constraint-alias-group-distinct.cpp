/* cf-test
purpose = "Do not conflate the product of a sum with a sum of a product after alias substitution."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class U>
concept Good = sizeof(U) > 0;
template<int N> struct Set {};
template<int N> using Alias = Set<2 * N>;
template<int I>
  requires Good<Set<2 * I + 1>>
int choose() {
  return 1;
}
template<int N>
  requires(Good<Alias<N + 1>> && true)
int choose() {
  return 42;
}
int main() {
  return choose<3>(); // cf-fail
}
