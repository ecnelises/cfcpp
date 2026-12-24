/* cf-test
purpose = "Rethrow an unhandled task exception from sync_wait"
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
  throw 42;
  co_return 1;
}
int main() {
  try {
    sync_wait(f());
  } catch (int n) {
    return n;
  }
  return 1;
}
