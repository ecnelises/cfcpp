/* cf-test
purpose = "C++26 equality constraints reject uncomparable values while permitting comparison against an unexpected error."
clauses = ["expected.object.eq"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <expected>
struct X {};
using R = std::expected<X, int>;
template <class A, class B>
concept Equal = requires(const A &x, const B &y) { x == y; };
static_assert(!Equal<R, R>);
static_assert(!Equal<R, int>);
static_assert(Equal<R, std::unexpected<int>>);
int main() { return 42; }
