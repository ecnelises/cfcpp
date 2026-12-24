/* cf-test
purpose = "Require an unexpanded pack in a friend expansion."
clauses = ["class.friend", "temp.variadic"]
mode = "diagnose"
code = "E.template.pack"
years = [26]
*/
class A;
class X {
  friend A...; // cf-fail
};
