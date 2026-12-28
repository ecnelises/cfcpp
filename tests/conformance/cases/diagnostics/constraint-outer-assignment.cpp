/* cf-test
purpose = "Do not specialize the outer mapping while choosing a copy assignment operator."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  int result;
  X &operator=(const X &)
    requires A<T>
  {
    result = 1;
    return *this;
  }
  X &operator=(const X &)
    requires(A<int> && true)
  {
    result = 42;
    return *this;
  }
};
int main() {
  using Y = X<int>;
  Y x, y;
  x = y; // cf-fail
  return x.result;
}
