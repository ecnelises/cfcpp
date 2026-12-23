/* cf-test
purpose = "Reject a queue whose value type differs from its underlying container."
clauses = ["container.adaptors.general","queue.defn"]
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
int main() { std::queue<int, std::deque<long>> invalid; } // cf-fail
