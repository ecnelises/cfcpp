/* cf-test
purpose = "Compose an identity alias template and a member alias during ordering."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> using Id = T;
template<class T> struct X {
  using Q = Id<T>;
  int f(int v) const
    requires A<Q>
  {
    return 1;
  }
  int f(int v) const
    requires(A<T> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
