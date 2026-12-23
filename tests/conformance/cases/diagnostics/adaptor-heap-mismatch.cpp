/* cf-test
purpose = "Require the priority queue and underlying sequence to agree on value type."
clauses = ["container.adaptors.general","priqueue.overview"]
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
int main() { std::priority_queue<int, std::vector<long>> invalid; } // cf-fail
