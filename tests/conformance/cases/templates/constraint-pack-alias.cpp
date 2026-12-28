/* cf-test
purpose = "Compose a pack alias with a pointer pattern and keep the position of the symbolic argument between fixed types."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.alias", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class... U> using Alias = Box<U *...>;
template<class... T>
  requires Good<Box<short *, T *..., int *>>
int choose(T...) {
  return 1;
}
template<class... T>
  requires(Good<Alias<short, T..., int>> && true)
int choose(T...) {
  return 42;
}
int main() { return choose(1, 2.0); }
