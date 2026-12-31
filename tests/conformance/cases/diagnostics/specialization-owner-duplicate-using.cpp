/* cf-test
purpose = "Reject a repeated pattern defined through different lookup paths."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.redecl"
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class> struct P {};
} // namespace N
using N::P;
template<class U> struct P<U *> {};
template<class W> struct N::P<W *> {}; // cf-fail
int main() { return 42; }
