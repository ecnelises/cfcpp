/* cf-test
purpose = "Share only the type specifiers of two typedef declarators in a class."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  typedef T R, *Q;
  template<class V>
  int f(V v) const
    requires A<Q>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<R *> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
