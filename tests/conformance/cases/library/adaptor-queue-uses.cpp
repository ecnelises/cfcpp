/* cf-test
purpose = "Propagate allocator support through a queue."
clauses = ["queue.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
static_assert(std::uses_allocator_v<std::queue<int>, std::allocator<int>>);
int main() { return 42; }
