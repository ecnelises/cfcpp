/* cf-test
purpose = "Bind the class alias when comparing non-template call operators."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  using Q = T;
  int operator()(int v)
    requires A<Q>
  {
    return 1;
  }
  int operator()(int v)
    requires(A<T> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}(0);
}
