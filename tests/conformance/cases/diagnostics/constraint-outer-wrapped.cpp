/* cf-test
purpose = "The enclosing parameter remains symbolic in a nested class specialization."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct Box {};
template<class T> struct X {
  int f(int v) const
    requires A<Box<T>>
  {
    return 1;
  }
  int f(int v) const
    requires(A<Box<int>> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
