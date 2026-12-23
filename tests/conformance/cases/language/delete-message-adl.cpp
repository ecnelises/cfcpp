/* cf-test
purpose = "Permit ADL to find a better candidate than a deleted fallback"
clauses = ["dcl.fct.def.delete","basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace A {
struct X {};
int f(X) { return 42; }
} // namespace A
void f(...) = delete;
int main() { return f(A::X{}); }
