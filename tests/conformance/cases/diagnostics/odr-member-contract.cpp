/* cf-test
purpose = "Detect a member precondition binding different predicate functions in two translation units."
clauses = ["dcl.contract.func", "basic.def.odr"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
years = [26]
units = ["units/odr-member-contract.cc"]
*/
namespace second { bool check(int); }
using second::check;
struct Item { int get(int x) pre(check(x)); }; // cf-fail
