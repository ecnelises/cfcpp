/* cf-test
purpose = "Recognize the alias of the enclosing type while ordering copy constructors."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  int result;
  X() = default;
  using Q = T;
  X(const X &)
    requires A<Q>
  {
    result = 1;
  }
  X(const X &)
    requires(A<T> && true)
  {
    result = 42;
  }
};
int main() {
  using Y = X<int>;
  Y x;
  return Y(x).result;
}
