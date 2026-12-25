/* cf-test
purpose = "The nominability restriction also applies to an explicit instantiation declaration."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "accept"
[cxx20]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace extra { template<int> int f() { return 17; } }
using namespace extra;
template<int> int f() { return 42; }
extern template int f<0>(); // cf-fail
