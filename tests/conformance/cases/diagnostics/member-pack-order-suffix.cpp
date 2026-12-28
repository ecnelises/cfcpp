/* cf-test
purpose = "Keep the expansion before the fixed argument during member ordering."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class... U>
concept Many = (... && (sizeof(U) > 0));
template<class... Ts> struct X {
  int f(int v) const
    requires Many<Ts..., int>
  {
    return 1;
  }
  int f(int v) const
    requires(Many<int, int> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
