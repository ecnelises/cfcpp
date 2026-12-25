/* cf-test
purpose = "Unqualified explicit instantiation cannot target a declaration only in an unrelated namespace."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace extra { template<int> int f() { return 17; } }
using namespace extra;
template int f<0>(); // cf-fail
