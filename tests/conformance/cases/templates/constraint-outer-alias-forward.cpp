/* cf-test
purpose = "Forward a class alias to a named concept in a member template."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept Via = A<T>;
template<class T> struct X {
  using Q = T;
  template<class V>
  int f(V v) const
    requires A<T>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Via<Q> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
