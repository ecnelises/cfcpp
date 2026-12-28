/* cf-test
purpose = "Do not conflate a pointer to a class parameter with a pointer to its concrete argument."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  int f(int v) const
    requires A<T *>
  {
    return 1;
  }
  int f(int v) const
    requires(A<int *> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
