/* cf-test
purpose = "Distinct class parameters keep distinct identities even when instantiated with the same type."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T, class U> struct X {
  int f(int v) const
    requires A<T>
  {
    return 1;
  }
  int f(int v) const
    requires(A<U> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, int>;
  return Y{}.f(0); // cf-fail
}
