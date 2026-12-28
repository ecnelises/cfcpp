/* cf-test
purpose = "Recover the declared alias target when choosing a converting constructor."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  int result;
  using Q = T;
  X(int)
    requires A<Q>
  {
    result = 1;
  }
  X(int)
    requires(A<T> && true)
  {
    result = 42;
  }
};
int main() {
  using Y = X<int>;
  return Y(0).result;
}
