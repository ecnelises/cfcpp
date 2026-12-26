/* cf-test
purpose = "A later local declarator cannot hide a parameter pack in an inner block."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class... T> void reset() {
  if (sizeof...(T)) {
    int first = 0, T = first; // cf-fail
  }
}
