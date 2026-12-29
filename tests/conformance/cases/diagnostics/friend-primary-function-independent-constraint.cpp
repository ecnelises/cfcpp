/* cf-test
purpose = "Reject repeated definitions constrained only by the inner parameter."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class U> // cf-fail
  friend int f(U)
    requires(sizeof(U) == 4)
  {
    return 42;
  }
};
int main() {
  X<int> x;
  X<double> y;
  return 42;
}
