/* cf-test
purpose = "Expose uses_allocator for all sequence adaptors."
clauses = ["queue.syn","stack.syn"]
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
using A = std::allocator<int>;
static_assert(std::uses_allocator_v<std::priority_queue<int>, A>);
static_assert(std::uses_allocator_v<std::stack<int>, A>);
static_assert(!std::uses_allocator_v<std::queue<int>, int>);
int main() { return 42; }
