/* cf-test
purpose = "Follow transitive directives in the earlier unqualified instantiation lookup."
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
namespace bridge { using namespace extra; }
using namespace bridge;
template<int> int f() { return 42; }
template int f<0>(); // cf-fail
int main() { return ::f<0>(); }
