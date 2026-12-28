/* cf-test
purpose = "Keep an expanded sizeof expression distinct from a fixed list of integers."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int... N>
concept Measures = (... && (N > 0));
template<class... Ts> struct X {
  int f(int v) const
    requires Measures<sizeof(Ts)...>
  {
    return 1;
  }
  int f(int v) const
    requires(Measures<4, 1> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y{}.f(0); // cf-fail
}
