/* cf-test
purpose = "Reject an element index equal to the tuple size."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
P a[2];
auto v = std::views::elements<2>(a); // cf-fail
