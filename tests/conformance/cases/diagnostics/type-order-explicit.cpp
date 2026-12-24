/* cf-test
purpose = "Reject an unauthorized explicit specialization of type_order"
clauses = ["compare.type"]
mode = "diagnose"
code = "E.template.specialization"
years = [26]
*/
#include <compare>
template <> struct std::type_order<bool, int> {}; // cf-fail
