/* cf-test
purpose = "Preserve the pointer layer of an alias in the atomic parameter mapping."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  using Q = T *;
  int f(int v) const
    requires A<T *>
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
