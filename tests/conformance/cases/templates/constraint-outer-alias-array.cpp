/* cf-test
purpose = "Expand an alias to an array of an enclosing template parameter."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  using Q = T[2];
  int f(int v) const
    requires A<T[2]>
  {
    return 1;
  }
  int f(int v) const
    requires(A<Q> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
