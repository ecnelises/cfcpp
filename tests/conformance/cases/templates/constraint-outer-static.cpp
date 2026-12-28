/* cf-test
purpose = "An ordinary static function compares the original type of the class alias."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  using Q = T;
  static int f(int v)
    requires A<Q>
  {
    return 1;
  }
  static int f(int v)
    requires(A<T> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y::f(0);
}
