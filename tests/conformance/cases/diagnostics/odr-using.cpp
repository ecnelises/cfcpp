/* cf-test
purpose = "Look up the original object behind the using-declaration in each unit."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-using.cc"]
*/
namespace B { int n; }
using B::n;
inline int run() { return n; } // cf-fail
