/* cf-test
purpose = "A class with no comparisons provides neither equality nor ordering"
clauses = ["concept.equalitycomparable","concept.totallyordered"]
mode = "constexpr"
*/
#include <concepts>
struct X {};
static_assert(!std::equality_comparable<X> && !std::totally_ordered<X> &&
              !std::equality_comparable_with<int, X>);
