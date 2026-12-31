/* cf-test
purpose = "Reject an unconstrained class pattern identical to the imported primary."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class T> struct P {};
} // namespace N
using namespace N;
template<class T> struct P<T> {}; // cf-fail
int main() { return 42; }
