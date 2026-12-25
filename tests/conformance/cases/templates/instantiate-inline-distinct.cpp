/* cf-test
purpose = "An unrelated variable template with a different name does not affect instantiation."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
inline namespace Yes { template<class T> int g(T) { return 42; } }
namespace Else { template<class> int other; }
using Else::other;
}
template int N::g(int);
int main() { return N::g(0); }
