/* cf-test
purpose = "A member function name is a binding in the class scope."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box {
  int T() { return 0; } // cf-fail
};
