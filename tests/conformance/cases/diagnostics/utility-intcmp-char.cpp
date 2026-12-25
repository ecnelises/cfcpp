/* cf-test
purpose = "Reject character types in std::in_range per [utility.intcmp] Mandates."
clauses = ["utility.intcmp"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.static_assert"
*/
#include <utility>

constexpr bool bad = std::in_range<char>(65); // cf-fail
