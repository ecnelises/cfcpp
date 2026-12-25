/* cf-test
purpose = "An explicit default and a supplied equivalent argument denote one class definition."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T, class = int> struct X {};
template<> struct X<long> {};
template<> struct X<long, int> {}; // cf-fail
