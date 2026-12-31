/* cf-test
purpose = "Reject a repeated qualified definition of a pattern previously found through a directive."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.redecl"
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class> struct P {};
} // namespace N
using namespace N;
template<class U> struct P<U *> {};
template<class W> struct N::P<W *> {}; // cf-fail
int main() { return 42; }
