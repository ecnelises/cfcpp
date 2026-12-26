/* cf-test
purpose = "Check local declarations against the parameter names on the definition."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box { int get() const; };
template<class U> int Box<U>::get() const {
  int U = 1; // cf-fail
  return U;
}
