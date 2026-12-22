/* cf-test
purpose = "Arrays inherit default-initialization requirements from the element type"
clauses = ["concept.default.init","dcl.init"]
mode = "constexpr"
*/
#include <concepts>
static_assert(std::default_initializable<int[3]> &&
              !std::default_initializable<const int[2]>);
