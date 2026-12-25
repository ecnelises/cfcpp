/* cf-test
purpose = "An explicit instantiation declaration still checks for an ambiguous terminal name."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace N {
inline namespace Yes { template<class T> int g(T) { return 42; } }
namespace Else { template<class> int g; }
using Else::g;
}
extern template int N::g(int); // cf-fail
