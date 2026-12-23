/* cf-test
purpose = "Tuple equality participates only with equal arity and comparable elements"
clauses = ["tuple.rel"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
struct X {};
template <class A, class B>
concept Eq = requires(const A &a, const B &b) { a == b; };
static_assert(!Eq<std::tuple<X>, std::tuple<X>> &&
              !Eq<std::tuple<int>, std::tuple<int, int>>);
int main() { return 42; }
