/* cf-test
purpose = "Deliver an lvalue reference from a task"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int n = 42;
task<int &> f() { co_return n; }
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
