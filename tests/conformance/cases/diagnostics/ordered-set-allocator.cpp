/* cf-test
purpose = "Require the set allocator value type to match its key."
clauses = ["set.overview","container.requirements.general"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <memory>
#include <set>
#include <functional>
std::set<int, std::less<int>, std::allocator<long>> s; // cf-fail
