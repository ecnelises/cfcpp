/* cf-test
purpose = "Match the same class pack in two call operator templates."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class... U>
concept Many = (... && (sizeof(U) > 0));
template<class... Ts> struct X {
  template<class V>
  int operator()(V v)
    requires Many<Ts...>
  {
    return 1;
  }
  template<class V>
  int operator()(V v)
    requires(Many<Ts...> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y{}(0);
}
