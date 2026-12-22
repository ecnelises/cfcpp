/* cf-test
purpose = "Invalid references to void fail within the concepts without a hard diagnostic"
clauses = ["concept.assignable","concept.equalitycomparable"]
mode = "constexpr"
*/
#include <concepts>
static_assert(!std::assignable_from<void, void> &&
              !std::equality_comparable<void>);
