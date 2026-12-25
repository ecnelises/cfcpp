/* cf-test
purpose = "Direct qualified namespace members hide a directive target for all drafts."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace extra { template<int> int f() { return 17; } }
namespace local {
using namespace extra;
template<int> int f() { return 42; }
}
template int local::f<0>();
int main() { return local::f<0>(); }
