/* cf-test
purpose = "An ordinary object introduced by a using-declaration competes with an inline namespace template at lookup."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace N {
inline namespace Yes { template<class T> int g(T) { return 42; } }
namespace Else { int g; }
using Else::g;
}
template int N::g(int); // cf-fail
