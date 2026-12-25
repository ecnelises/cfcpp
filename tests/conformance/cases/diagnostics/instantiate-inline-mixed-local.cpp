/* cf-test
purpose = "Unqualified template declaration lookup detects a conflict with an imported variable template."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace N {
inline namespace Yes { template<class T> int g(T) { return 42; } }
namespace Else { template<class> int g; }
using Else::g;
template int g(int); // cf-fail
}
