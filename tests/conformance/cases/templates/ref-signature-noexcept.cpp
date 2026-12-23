/* cf-test
purpose = "Deduce cv qualifiers and exception specification through an inner function type"
clauses = ["temp.spec.partial","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec","temp.deduct.type"]
*/
template <class T> constexpr bool ok = false;
template <class R, bool E, class... A>
constexpr bool ok<R(A...) const noexcept(E)> = E;
static_assert(ok<int() const noexcept>);
int main() { return 42; }
