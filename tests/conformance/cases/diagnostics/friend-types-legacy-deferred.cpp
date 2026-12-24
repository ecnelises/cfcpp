/* cf-test
purpose = "Check the dialect even when a template is never instantiated."
clauses = ["class.friend", "temp.variadic"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
template <class... T> class X {
  friend T...; // cf-fail
};
