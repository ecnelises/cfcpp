/* cf-test
purpose = "Reject a nondependent incomplete result in an unused definition."
clauses = ["dcl.fct.def.general"]
mode = "diagnose"
code = "E.type.incomplete"
*/
template<class T> struct S f(T) { // cf-fail
  return {};
}
int main() { return 42; }
