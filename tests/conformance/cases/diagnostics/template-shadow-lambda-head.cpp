/* cf-test
purpose = "A generic lambda's parameter scope is nested in the surrounding template."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> auto make() {
  return []<class T>(T x) { return x; }; // cf-fail
}
