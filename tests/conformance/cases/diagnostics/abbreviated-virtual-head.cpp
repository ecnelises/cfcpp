/* cf-test
purpose = "A virtual member template is invalid even before instantiation."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.virtual"
*/
struct X {
  template<class T> virtual int take(T); // cf-fail
};
