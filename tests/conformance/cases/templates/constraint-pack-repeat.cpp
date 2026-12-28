/* cf-test
purpose = "Multiple expansions of one pack preserve the order and multiplicity of every mapped argument."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.alias", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class... U> using Alias = Box<U..., U...>;
template<class T>
  requires Good<Box<T, int, T, int>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<T, int>> && true)
int choose(T) {
  return 42;
}
int main() { return choose(1); }
