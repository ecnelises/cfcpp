/* cf-test
purpose = "Require the map allocator value type to match the stored pair."
clauses = ["map.overview","container.requirements.general"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <memory>
#include <map>
#include <functional>
std::map<int, int, std::less<int>, std::allocator<int>> m; // cf-fail
