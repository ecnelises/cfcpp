/* cf-test
purpose = "A mismatched ellipsis prevents a copy constructor from being explicitly defaulted after its first declaration."
clauses = ["dcl.fct.def.default", "class.copy.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct X {
  X(const X&, ...);
};
X::X(const X&, ...) = default; // cf-fail
