/* cf-test
purpose = "An abbreviated member has the same identity as the equivalent explicit member template."
clauses = ["class.mem", "temp.mem", "dcl.fct"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct Value {
  template<class T> int read(T);
  int read(auto); // cf-fail
};
