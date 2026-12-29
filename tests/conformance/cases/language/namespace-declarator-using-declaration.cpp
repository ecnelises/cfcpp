/* cf-test
purpose = "Use a parameter type imported into the target namespace."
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
using V::X;
int f(X);
} // namespace N
int N::f(X v) { return v.x; }
int main() { return N::f({42}); }
