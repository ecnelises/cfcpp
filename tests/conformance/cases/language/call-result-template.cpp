/* cf-test
purpose = "Adjust a cv-qualified scalar result of a function template."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T> const T f(T x) { return x; }
static_assert(std::is_same_v<decltype(f(42)), int>);
int main() { return f(42); }
