/* cf-test
purpose = "Use a constant from a nested namespace in an initializer."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace N {
namespace P {
extern int x;
constexpr int v = 42;
} // namespace P
} // namespace N
int N::P::x = v;
int main() { return N::P::x; }
