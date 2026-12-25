/* cf-test
purpose = "Only the C++20 draft permits a template found by the directive to compete here."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "accept"
[cxx20]
mode = "diagnose"
code = "E.template.specialization"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
namespace extra { template<int> int f() { return 17; } }
using namespace extra;
template<int> int f() { return 42; }
template int f<0>(); // cf-fail
int main() { return ::f<0>(); }
