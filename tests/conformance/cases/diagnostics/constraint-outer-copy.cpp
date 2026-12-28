/* cf-test
purpose = "A copy constructor cannot use the current class argument to order different constraints."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  int result;
  X() = default;
  X(const X &)
    requires A<T>
  {
    result = 1;
  }
  X(const X &)
    requires(A<int> && true)
  {
    result = 42;
  }
};
int main() {
  using Y = X<int>;
  Y x;
  return Y(x).result; // cf-fail
}
