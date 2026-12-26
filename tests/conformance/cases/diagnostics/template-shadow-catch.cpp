/* cf-test
purpose = "An exception declaration cannot hide a constant template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<int N> void handle() {
  try { throw N; }
  catch (int N) {} // cf-fail
}
