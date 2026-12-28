/* cf-test
purpose = "Two mentions of the same outer parameter identify the same atomic argument."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  int f(int v) const
    requires A<T>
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
