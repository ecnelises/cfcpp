/* cf-test
purpose = "Reject an unauthorized partial specialization of type_order"
clauses = ["compare.type"]
mode = "diagnose"
code = "E.template.specialization"
years = [26]
*/
#include <compare>
template <class T> struct std::type_order<T, int> {}; // cf-fail
