/* cf-test
purpose = "Reject a stack backed by a vector of another value type."
clauses = ["container.adaptors.general","stack.defn"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
int main() { std::stack<int, std::vector<long>> invalid; } // cf-fail
