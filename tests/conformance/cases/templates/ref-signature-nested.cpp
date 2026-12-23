/* cf-test
purpose = "A class template argument containing a function type is a variable specialization pattern"
clauses = ["temp.spec.partial","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec","temp.deduct.type"]
*/
template <class...> struct F {};
template <class T> constexpr bool ok = false;
template <class R, bool E, class... A>
constexpr bool ok<F<R(A...) const noexcept(E)>> = E;
static_assert(ok<F<int() const noexcept>>);
int main() { return 42; }
