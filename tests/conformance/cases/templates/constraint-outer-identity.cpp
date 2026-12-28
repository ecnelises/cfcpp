/* cf-test
purpose = "Expand a transparent alias of an enclosing parameter on a static member template."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> using Id = T;
template<class T> struct X {
  template<class V>
  static int f(V v)
    requires A<Id<T>>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(A<T> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y::f(0);
}
