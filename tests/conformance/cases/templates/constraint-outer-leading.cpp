/* cf-test
purpose = "Order leading requires-clauses with the same outer type after concept forwarding."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept Via = A<T>;
template<class T> struct X {
  template<class V>
    requires A<T>
  int f(V v) const {
    return 1;
  }
  template<class V>
    requires(Via<T> && true)
  int f(V v) const {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
