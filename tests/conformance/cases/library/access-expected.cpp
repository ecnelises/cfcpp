/* cf-test
purpose = "The void base of bad_expected_access has no public default constructor."
clauses = ["expected.bad.void","class.access","meta.unary.prop"]
mode = "constexpr"
years = [23,26]
*/
#include <expected>
static_assert(!std::is_default_constructible_v<std::bad_expected_access<void>>);
int main() { return 42; }
