/* cf-test
purpose = "Verify specialization against the primary selected by a using-declaration."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class T> struct P {};
} // namespace N
using N::P;
template<class T> struct P<T> {}; // cf-fail
int main() { return 42; }
