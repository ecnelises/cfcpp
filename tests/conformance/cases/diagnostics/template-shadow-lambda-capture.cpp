/* cf-test
purpose = "An init-capture binds a new name inside the lambda."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> auto make() {
  return [T = 1] { return T; }; // cf-fail
}
