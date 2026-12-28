/* cf-test
purpose = "Require the argument list after an explicitly disambiguated member function template."
clauses = ["temp.names", "expr.ref"]
mode = "diagnose"
code = "E.template"
*/
struct X {
  template<class T> int a(T n) { return n; }
};
int main() {
  X x;
  return x.template a(42); // cf-fail
}
