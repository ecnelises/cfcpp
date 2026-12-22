/* cf-test
purpose = "Transparent binary arithmetic uses heterogeneous usual arithmetic conversions"
clauses = ["arithmetic.operations"]
mode = "constexpr"
*/
#include <functional>
static_assert(std::is_same_v<decltype(std::plus<>{}(2, 3L)), long>);
static_assert(std::plus<>{}(39, 3L) == 42);
static_assert(std::minus<>{}(45L, 3) == 42 && std::multiplies<>{}(7L, 6) == 42);
static_assert(std::divides<>{}(84L, 2) == 42 &&
              std::modulus<>{}(85, 43L) == 42);
static_assert(std::negate<>{}(-42L) == 42);
