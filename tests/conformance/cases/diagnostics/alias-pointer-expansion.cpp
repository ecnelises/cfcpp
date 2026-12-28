/* cf-test
purpose = "An invalid element of a transformed alias pack outside substitution is diagnosed at the pointer declarator."
clauses = ["temp.variadic", "temp.alias", "dcl.ptr"]
mode = "diagnose"
code = "E.type.reference"
*/
template<class... Ts> struct List {};
template<class... Ts> using Ptrs = List<Ts *...>; // cf-fail
Ptrs<char, int &> rejected;
