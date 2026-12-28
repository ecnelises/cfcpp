/* cf-test
purpose = "Map fixed and symbolic arguments through a variadic concept-id with a transformed pattern."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.constr.normal", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class... U>
concept Good = sizeof...(U) > 0;
template<class... U>
concept Via = Good<U *...>;
template<class... T>
  requires Good<short *, T *..., int *>
int choose(T...) {
  return 1;
}
template<class... T>
  requires(Via<short, T..., int> && true)
int choose(T...) {
  return 42;
}
int main() { return choose(1, 2.0); }
