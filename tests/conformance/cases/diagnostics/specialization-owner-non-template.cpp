/* cf-test
purpose = "Respect a local non-template that hides the imported primary."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace N {
template<class> struct P {};
} // namespace N
namespace B {
using namespace N;
struct P {};
template<class T> struct P<T *> {}; // cf-fail
} // namespace B
int main() { return 42; }
