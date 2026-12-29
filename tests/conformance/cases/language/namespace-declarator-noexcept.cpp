/* cf-test
purpose = "Bind an unqualified constant in a noexcept condition."
clauses = ["basic.scope.namespace", "except.spec"]
mode = "run"
result = 42
*/
namespace N {
constexpr bool safe = true;
int f() noexcept;
} // namespace N
int N::f() noexcept(safe) { return 42; }
int main() { return N::f(); }
