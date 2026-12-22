/* cf-test
purpose = "Normalization of arithmetic concepts makes signed_integral more constrained than integral"
clauses = ["temp.constr.order","concepts.arithmetic"]
mode = "run"
result = 42
*/
#include <concepts>
template <std::integral T> int pick(T) { return 1; }
template <std::signed_integral T> int pick(T) { return 42; }
int main() { return pick(1); }
