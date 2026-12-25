/* cf-test
purpose = "Apply unqualified instantiation lookup at the common enclosing namespace of a directive and its target."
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
namespace owner {
namespace extra { template<int> int f() { return 17; } }
using namespace extra;
template<int> int f() { return 42; }
template int f<0>(); // cf-fail
}
int main() { return owner::f<0>(); }
