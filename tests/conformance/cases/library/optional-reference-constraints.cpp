/* cf-test
purpose = "A reference optional accepts an existing integer lvalue and rejects conversions that would create a temporary integer."
clauses = ["optional.ref.ctor","optional.ref.assign"]
mode = "constexpr"
years = [26]
*/
#include <optional>
template<class T>
constexpr bool valid = std::is_constructible_v<std::optional<const int&>,T>;
static_assert(valid<int&>);
static_assert(valid<const int&>);
static_assert(!valid<int>);
static_assert(!valid<double&>);
