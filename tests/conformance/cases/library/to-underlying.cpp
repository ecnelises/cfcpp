/* cf-test
purpose = "Conversion to the underlying type retains the value and signedness of an enumeration."
clauses = ["utility.underlying"]
mode = "constexpr"
years = [23,26]
*/
#include <utility>
#include <type_traits>
enum class Status : unsigned short { ok = 42 };
static_assert(std::to_underlying(Status::ok) == 42);
static_assert(std::is_same_v<decltype(std::to_underlying(Status::ok)), unsigned short>);
