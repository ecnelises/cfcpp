/* cf-test
purpose = "A variable template conflicts with a function during lookup before deduction can discard either candidate."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace N {
inline namespace Yes { template<class T> int g(T) { return 42; } }
namespace Else { template<class> int g; }
using Else::g;
}
template int N::g(int); // cf-fail
