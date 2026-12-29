/* cf-test
purpose = "Find a parameter type via a using-directive of the target namespace."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace V {
struct X {
  int x;
};
} // namespace V
namespace N {
using namespace V;
int f(X);
} // namespace N
int N::f(X v) { return v.x; }
int main() { return N::f({42}); }
