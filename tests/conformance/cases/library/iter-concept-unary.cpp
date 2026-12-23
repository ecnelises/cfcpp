/* cf-test
purpose = "Distinguish a unary callable and predicate from a binary one"
clauses = ["indirectcallable.indirectinvocable"]
mode = "constexpr"
*/
#include <iterator>
struct P {
  short operator()(int) const;
};
static_assert(std::indirectly_unary_invocable<P, int *>);
static_assert(std::indirect_unary_predicate<P, int *>);
static_assert(!std::indirect_binary_predicate<P, int *, int *>);
