/* cf-test
purpose = "Deduce the indirect invocation result across a heterogeneous pack"
clauses = ["indirectcallable.indirectinvocable","iterator.synopsis"]
mode = "constexpr"
*/
#include <iterator>
struct P {
  short operator()(int, long) const;
};
static_assert(std::same_as<std::indirect_result_t<P, int *, long *>, short>);
