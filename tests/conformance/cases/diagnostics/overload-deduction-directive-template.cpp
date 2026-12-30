/* cf-test
purpose = "Defer deduction when another namespace supplies a function template."
clauses = ["temp.deduct.call", "namespace.udir"]
mode = "diagnose"
code = "E.overload.none"
*/
namespace N {
template<class T> T f(T);
}
namespace M {
int f(int x) { return x + 1; }
} // namespace M
using namespace N;
using namespace M;
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); } // cf-fail
