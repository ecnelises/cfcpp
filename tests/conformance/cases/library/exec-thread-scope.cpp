/* cf-test
purpose = "Synchronize with a final disassociation on another thread"
clauses = ["exec.scope.simple.counting", "exec.sync.wait"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <thread>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  simple_counting_scope scope;
  auto a = scope.get_token().try_associate();
  int n = 0;
  std::thread t([&] {
    n = 42;
    a = {};
  });
  auto r = sync_wait(scope.join());
  int result = r ? n : 0;
  t.join();
  return result;
}
