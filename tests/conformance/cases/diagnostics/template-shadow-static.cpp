/* cf-test
purpose = "A static data member cannot bind the enclosing type parameter name."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box {
  static int T; // cf-fail
};
