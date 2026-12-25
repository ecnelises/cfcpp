/* cf-test
purpose = "Reject an underlying element without tuple metadata."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
int a[3];
auto v = std::views::keys(a); // cf-fail
