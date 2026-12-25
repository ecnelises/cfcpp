/* cf-test
purpose = "Following two paths to the same inline function template leaves a single match."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
inline namespace version { template<int> int f() { return 42; } }
using namespace version;
template int f<0>();
int main() { return f<0>(); }
