/* cf-test
purpose = "Keep the same deduced constant parameter on both sides of a comparison."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<auto N>
concept Number = N > 0;
template<auto N> struct X {
  template<class V>
  int f(V v) const
    requires Number<N>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Number<N> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<4>;
  return Y{}.f(0);
}
