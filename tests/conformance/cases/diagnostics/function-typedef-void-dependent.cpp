/* cf-test
purpose = "Reject a function parameter that becomes void after substitution."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> int f(T) {
  return 42;
}
int main() { return f<void>(); } // cf-fail
