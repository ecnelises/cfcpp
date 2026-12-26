/* cf-test
purpose = "A local in a lambda body cannot hide an enclosing template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<int N> auto make() {
  return [] {
    int N = 0; // cf-fail
    return N;
  };
}
