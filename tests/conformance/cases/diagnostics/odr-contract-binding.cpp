/* cf-test
purpose = "Detect an inline precondition binding different predicate functions in two translation units."
clauses = ["dcl.contract.func", "basic.def.odr"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
years = [26]
units = ["units/odr-contract-binding.cc"]
*/
namespace second { bool check(int); }
using second::check;
inline int read(int x) pre(check(x)) { return x; } // cf-fail
