/* cf-test
purpose = "Use an expression operand with a type supplied by the mapping in an unevaluated context."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace decl_case {
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(decltype(T{} + 0))>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<short> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace decl_case
namespace deref_case {
using P = int *;
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(*T{})>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<P> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace deref_case
int main() {
  return decl_case::run() == 42 && deref_case::run() == 42 ? 42 : 1;
}
