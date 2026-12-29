/* cf-test
purpose = "Do not use a prior qualified initializer scope after a comma."
clauses = ["basic.scope.namespace"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
constexpr int x = 42;
extern int y;
} // namespace N
int N::y = x, z = x; // cf-fail
int main() { return z; }
