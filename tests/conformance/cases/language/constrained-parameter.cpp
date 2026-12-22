/* cf-test
purpose = "A type-constraint limits the domain of a function template."
clauses = ["temp.param","temp.constr"]
mode = "constexpr"
*/
#include <concepts>
template<std::integral T> constexpr int choose(T) { return 42; }
constexpr int choose(...) { return 7; }
static_assert(choose(4) == 42 && choose(1.5) == 7);
