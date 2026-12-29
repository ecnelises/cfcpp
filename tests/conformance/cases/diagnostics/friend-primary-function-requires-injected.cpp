/* cf-test
purpose = "Check constraints mentioning the injected class type."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class U> // cf-fail
    requires(sizeof(X) > 0)
  friend int f(U);
};
int main() {
  X<int> x;
  return 42;
}
