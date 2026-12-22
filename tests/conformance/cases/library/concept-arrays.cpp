/* cf-test
purpose = "Array swappability recurses over elements and checks matching extents"
clauses = ["concept.swappable"]
mode = "constexpr"
*/
#include <concepts>
static_assert(std::swappable<int[2]> && std::swappable<int[2][3]> &&
              !std::swappable<const int[2]>);
static_assert(!std::swappable_with<int (&)[2], int (&)[3]>);
