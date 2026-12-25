/* cf-test
purpose = "An explicitly defaulted assignment operator must use a reference parameter."
clauses = ["class.copy.assign", "dcl.fct.def.default"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct X {
  X& operator=(X) = default; // cf-fail
};
