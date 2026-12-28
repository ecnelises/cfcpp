/* cf-test
purpose = "Two corresponding empty class pack mappings remain comparable."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class... U>
concept Many = (... && (sizeof(U) > 0));
template<class... Ts> struct X {
  int f(int v) const
    requires Many<Ts...>
  {
    return 1;
  }
  int f(int v) const
    requires(Many<Ts...> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<>;
  return Y{}.f(0);
}
