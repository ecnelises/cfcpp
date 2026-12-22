/* cf-test
purpose = "Arithmetic, lvalue and void common types satisfy their respective common concepts"
clauses = ["concept.common","concept.commonref"]
mode = "constexpr"
*/
#include <concepts>
static_assert(std::common_reference_with<int &, const int &> &&
              std::common_with<short, double>);
static_assert(std::common_with<void, void>);
