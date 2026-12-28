/* cf-test
purpose = "A member constraint on the class parameter cannot become a constraint on int at instantiation."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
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
    requires(A<int> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
