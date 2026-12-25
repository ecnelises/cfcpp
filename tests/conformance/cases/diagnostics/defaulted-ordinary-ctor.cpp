/* cf-test
purpose = "A converting constructor with an ordinary parameter is ineligible for explicit defaulting."
clauses = ["dcl.fct.def.default", "class.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct X {
  X(int) = default; // cf-fail
};
