/* cf-test
purpose = "Stop unqualified lookup at a local declaration before a directive would contribute at an outer scope."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace extra { template<int> int f() { return 17; } }
namespace local {
using namespace extra;
template<int> int f() { return 42; }
template int f<0>();
}
int main() { return local::f<0>(); }
