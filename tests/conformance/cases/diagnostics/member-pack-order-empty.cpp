/* cf-test
purpose = "An expansion that happens to be empty remains distinct from an empty argument list."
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
    requires(Many<> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<>;
  return Y{}.f(0); // cf-fail
}
