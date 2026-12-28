/* cf-test
purpose = "Order copy assignment operators by the original type of their class alias."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  int result;
  using Q = T;
  X &operator=(const X &)
    requires A<Q>
  {
    result = 1;
    return *this;
  }
  X &operator=(const X &)
    requires(A<T> && true)
  {
    result = 42;
    return *this;
  }
};
int main() {
  using Y = X<int>;
  Y x, y;
  x = y;
  return x.result;
}
