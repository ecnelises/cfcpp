/* cf-test
purpose = "Switch namespaces at a comma between two qualified declarators."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace A {
constexpr int n = 40;
extern int v;
} // namespace A
namespace B {
constexpr int n = 2;
extern int v;
} // namespace B
int A::v = n, B::v = n;
int main() { return A::v + B::v; }
