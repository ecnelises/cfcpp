/* cf-test
purpose = "A virtual member function cannot be an abbreviated function template."
clauses = ["dcl.fct", "temp.mem"]
mode = "diagnose"
code = "E.template.virtual"
*/
struct X {
  virtual int take(auto); // cf-fail
};
