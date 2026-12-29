/* cf-test
purpose = "A cv-qualified void parameter cannot disappear."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> int f(const void) {
  return 42;
}
int main() { return f<int>(); } // cf-fail
