/* cf-test
purpose = "An explicitly defaulted copy constructor cannot have a default argument."
clauses = ["dcl.fct.def.default", "class.copy.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct X {
  X(const X&, int = 42) = default; // cf-fail
};
