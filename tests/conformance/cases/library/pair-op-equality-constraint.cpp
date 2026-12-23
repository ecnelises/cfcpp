/* cf-test
purpose = "Pair equality is constrained by element equality"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {};
template <class T>
concept Eq = requires(const T &t) { t == t; };
static_assert(!Eq<std::pair<X, int>>);
int main() { return 42; }
