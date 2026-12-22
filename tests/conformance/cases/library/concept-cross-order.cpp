/* cf-test
purpose = "Arithmetic types compare across different ranks using their comparison common type"
clauses = ["concept.equalitycomparable","concept.totallyordered"]
mode = "constexpr"
*/
#include <concepts>
static_assert(std::equality_comparable_with<int, unsigned> &&
              std::totally_ordered_with<short, double>);
