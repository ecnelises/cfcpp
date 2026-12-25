/* cf-test
purpose = "Merging a forward declaration does not remove the subsequent class template definition from comparison."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-template-forward.cc"]
*/
template<class T> struct Cell { long n; }; // cf-fail
