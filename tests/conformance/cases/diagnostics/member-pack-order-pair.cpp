/* cf-test
purpose = "The instantiated two-element list cannot replace the expansion during ordering."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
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
    requires(Many<int, char> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y{}.f(0); // cf-fail
}
