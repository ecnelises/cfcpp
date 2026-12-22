/* cf-test
purpose = "Missing common types leave both concepts unsatisfied on unrelated operands"
clauses = ["concept.common","concept.commonref"]
mode = "constexpr"
*/
#include <concepts>
struct X {};
static_assert(!std::common_with<X, int> &&
              !std::common_reference_with<int &, X &>);
