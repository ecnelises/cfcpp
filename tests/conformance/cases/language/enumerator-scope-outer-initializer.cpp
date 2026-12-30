/* cf-test
purpose = "Let an unqualified name in its own initializer refer to a visible outer declaration."
clauses = ["basic.scope.pdecl"]
mode = "run"
result = 42
*/
namespace A {
constexpr int x = 40;
namespace B {
enum { x = x + 2 };
}
} // namespace A
int main() { return A::B::x; }
