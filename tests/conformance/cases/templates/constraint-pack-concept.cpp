/* cf-test
purpose = "Expand a mapped argument pack again in a nested concept without using the concrete call arguments."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.constr.normal", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class... U>
concept Base = Good<Box<U *...>>;
template<class... U>
concept Via = Base<U...>;
template<class... T>
  requires Good<Box<short *, T *..., int *>>
int choose(T...) {
  return 1;
}
template<class... T>
  requires(Via<short, T..., int> && true)
int choose(T...) {
  return 42;
}
int main() { return choose(1, 2.0); }
