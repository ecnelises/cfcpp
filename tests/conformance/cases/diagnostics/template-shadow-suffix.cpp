/* cf-test
purpose = "A trailing constraint and return type do not end template parameter scope."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> auto f() noexcept -> int requires true {
  int T = 42; // cf-fail
  return T;
}
