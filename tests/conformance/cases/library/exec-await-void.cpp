/* cf-test
purpose = "Complete without a value after suspend_never"
clauses = ["exec.connect", "exec.awaitable"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() { return sync_wait(std::suspend_never{}) ? 42 : 0; }
