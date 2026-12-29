/* cf-test
purpose = "Apply the definition rule to trailing requires-clauses."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class U> // cf-fail
  friend int f(X, U)
    requires(sizeof(T) > 1);
};
int main() {
  X<int> x;
  return 42;
}
