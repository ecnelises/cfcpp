/* cf-test
purpose = "Use the imported global template body in a constant expression after redeclaration."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_constexpr.cppm"]
mode = "run"
result = 42
*/
import attach_global_constexpr;
template<class U> constexpr int f(U);
static_assert(f(10) == 10);
int main() { return f(42); }
