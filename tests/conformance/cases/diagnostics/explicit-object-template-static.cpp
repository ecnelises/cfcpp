/* cf-test
purpose = "Check the static restriction on an uninstantiated function template"
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.object.qualifier"
years = [23,26]
*/
struct S {
  template <class T> static void f(this T &s); // cf-fail
};
