/* cf-test
purpose = "A qualified lookup with a matching inline member stops before an unrelated directive."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
inline namespace Yes { template<class T> int g(T) { return 42; } }
namespace Else { template<class> int g; }
using namespace Else;
}
template int N::g(int);
int main() { return N::g(0); }
