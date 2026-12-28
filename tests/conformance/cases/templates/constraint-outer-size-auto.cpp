/* cf-test
purpose = "Compare a repeated dependent size query for a deduced constant parameter."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<auto N>
concept Number = N > 0;
template<class T> struct X {
  template<class V>
  int f(V v) const
    requires Number<sizeof(T)>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Number<sizeof(T)> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
