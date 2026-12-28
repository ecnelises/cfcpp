/* cf-test
purpose = "A type argument forwarded through a named concept keeps its enclosing position."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept Via = A<T>;
template<class T, class U> struct X {
  template<class V>
  int f(V v) const
    requires A<T>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Via<T> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, int>;
  return Y{}.f(0);
}
