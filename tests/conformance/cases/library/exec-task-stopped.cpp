/* cf-test
purpose = "Handle an unhandled stop in a task"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
task<int> f() {
  co_await just_stopped();
  co_return 1;
}
int main() { return !sync_wait(f()) ? 42 : 1; }
