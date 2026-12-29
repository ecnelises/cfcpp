/* cf-test
purpose = "Do not leak function parameter lookup into the next declaration."
clauses = ["basic.scope.namespace"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace N {
using X = int;
int f(int);
} // namespace N
int N::f(X x) { return x; }
X y = 42; // cf-fail
int main() { return N::f(y); }
