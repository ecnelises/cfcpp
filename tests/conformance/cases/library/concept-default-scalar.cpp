/* cf-test
purpose = "A value-initializable const integer is not default-initializable"
clauses = ["concept.default.init","dcl.init"]
mode = "constexpr"
*/
#include <concepts>
static_assert(std::is_default_constructible_v<const int> &&
              !std::default_initializable<const int> &&
              !std::default_initializable<void>);
