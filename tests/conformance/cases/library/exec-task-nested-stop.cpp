/* cf-test
purpose = "Forward a stopped child without resuming the parent"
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
task<int> g() {
  co_await just_stopped();
  co_return 0;
}
task<int> f() {
  try {
    co_return co_await g();
  } catch (...) {
    co_return 2;
  }
}
int main() { return sync_wait(f()) ? 1 : 42; }
