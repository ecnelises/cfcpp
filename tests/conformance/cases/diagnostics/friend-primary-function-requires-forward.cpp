/* cf-test
purpose = "Require a definition when the template head constraint refers to an outer parameter."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class U> // cf-fail
    requires(sizeof(T) > 1)
  friend int f(X, U);
};
int main() {
  X<int> x;
  return 42;
}
