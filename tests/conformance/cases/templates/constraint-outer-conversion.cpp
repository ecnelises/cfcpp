/* cf-test
purpose = "Compare class aliases while selecting a constrained conversion function."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  using Q = T;
  operator int() const
    requires A<Q>
  {
    return 1;
  }
  operator int() const
    requires(A<T> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{};
}
